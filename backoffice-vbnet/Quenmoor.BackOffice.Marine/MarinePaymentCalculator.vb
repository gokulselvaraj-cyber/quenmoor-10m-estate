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
    Public Class MarinePaymentCalculatorRow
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
    ''' Marine payment loads for the nightly close.
    ''' </summary>
    Public Class MarinePaymentCalculator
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
        ''' Marine payment flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment archives for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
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
        ''' Marine payment posts for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePaymentNo2(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarinePaymentByStatus(ByVal marineRef As String) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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
        ''' Marine payment posts before it reaches the ledger.
        ''' </summary>
        Public Function FindMarinePaymentByStatus2(ByVal marineRef As String) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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
        ''' Marine payment approves for the monthly bordereau.
        ''' </summary>
        Public Function FindMarinePaymentByKey(ByVal grossWeightKg As Decimal) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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
        ''' Marine payment approves for the claims handler queue.
        ''' </summary>
        Public Function FindMarinePaymentOpen(ByVal marineRef As String) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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
        ''' Marine payment extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode3(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment allocates for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment screens when the vessel changes flag.
        ''' </summary>
        Public Function FindMarinePaymentOpen2(ByVal expiryDate As Date) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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
        ''' Marine payment loads for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine payment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode4(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass3(ByVal rec As MarinePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine payment extracts so finance can reconcile.
        ''' </summary>
        Public Function FindMarinePaymentByBroker(ByVal expiryDate As Date) As List(Of MarinePaymentCalculatorRow)
            Dim result As New List(Of MarinePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, MARINE_REF, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG, EXPIRY_DATE FROM dbo.MARINE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePaymentCalculatorRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
