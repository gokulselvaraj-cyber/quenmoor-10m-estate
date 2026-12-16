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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore payment record as stored by the back office.</summary>
    Public Class OffshorePaymentServiceRow
        Public Property PaymentNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property LineCount As Integer
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property CargoClass As String
        Public Property GrossWeightKg As Decimal
        Public Property Quantity As Integer
        Public Property ApprovedFlag As Boolean
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Offshore payment screens before it reaches the ledger.
    ''' </summary>
    Public Class OffshorePaymentService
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
        ''' Offshore payment allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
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
        ''' Offshore payment screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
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
        ''' Offshore payment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshorePaymentByBroker(ByVal surveyorRef As String) As List(Of OffshorePaymentServiceRow)
            Dim result As New List(Of OffshorePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM dbo.OFFSHORE_PAYMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore payment enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore payment extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshorePaymentByPeriod(ByVal expiryDate As Date) As List(Of OffshorePaymentServiceRow)
            Dim result As New List(Of OffshorePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM dbo.OFFSHORE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore payment loads before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshorePaymentByKey(ByVal expiryDate As Date) As List(Of OffshorePaymentServiceRow)
            Dim result As New List(Of OffshorePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM dbo.OFFSHORE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore payment flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshorePaymentOpen(ByVal taxAmount As Decimal) As List(Of OffshorePaymentServiceRow)
            Dim result As New List(Of OffshorePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM dbo.OFFSHORE_PAYMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore payment approves for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore payment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As OffshorePaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore payment reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshorePaymentByKey2(ByVal paymentNo As String) As List(Of OffshorePaymentServiceRow)
            Dim result As New List(Of OffshorePaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, INSURED_NAME FROM dbo.OFFSHORE_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore payment extracts for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
