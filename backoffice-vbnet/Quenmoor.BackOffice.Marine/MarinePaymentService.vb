'-----------------------------------------------------------------------
' <copyright company="Quenmoor Marine & Cargo">
'     Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
' </copyright>
'-----------------------------------------------------------------------
Option Strict On
Option Explicit On

Imports System
Imports System.Collections.Generic
Imports System.Data
Imports System.Data.SqlClient
Imports System.Linq
Imports System.Runtime.InteropServices

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine payment record as stored by the back office.</summary>
    Public Class MarinePaymentServiceRow
        Public Property PaymentNo As String
        Public Property MarineRef As String
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Marine payment reconciles ahead of the audit cut-off.
    ''' </summary>
    Public Class MarinePaymentService
        Implements IDisposable

        Private ReadOnly _connectionString As String
        Private _disposed As Boolean

        Public Sub New()
            _connectionString = ConfigurationHelper.GetConnectionString("QuenmoorBackOffice")
        End Sub

        Public Sub New(ByVal connectionString As String)
            _connectionString = connectionString
        End Sub

        ''' <summary>
        ''' Marine payment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment screens for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment validates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment allocates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment extracts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment validates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindMarinePaymentByStatus(ByVal lineCount As Integer) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment flags so finance can reconcile.
        ''' </summary>
        Public Function FindMarinePaymentByBroker(ByVal paymentNo As String) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment loads after the broker amends the slip.
        ''' </summary>
        Public Function FindMarinePaymentByBroker2(ByVal portOfDischarge As String) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarinePaymentByBroker3(ByVal portOfDischarge As String) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment loads for sanction screening.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindMarinePaymentByKey(ByVal paymentNo As String) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment allocates for sanction screening.
        ''' </summary>
        Public Function FindMarinePaymentOpen(ByVal expiryDate As Date) As List(Of MarinePaymentServiceRow)
            Dim result As New List(Of MarinePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine payment loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As MarinePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
