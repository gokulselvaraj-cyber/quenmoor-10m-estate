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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo cancellation record as stored by the back office.</summary>
    Public Class CargoCancellationCalculatorRow
        Public Property CancellationNo As String
        Public Property CargoRef As String
        Public Property SurveyorRef As String
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property Priority As Integer
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property Quantity As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Cargo cancellation screens when the surveyor report arrives.
    ''' </summary>
    Public Class CargoCancellationCalculator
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
        ''' Cargo cancellation approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation loads for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation archives for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation loads for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoCancellationByPeriod(ByVal countryCode As String) As List(Of CargoCancellationCalculatorRow)
            Dim result As New List(Of CargoCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.CARGO_CANCELLATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cancellation posts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Cargo cancellation screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancellationNo2(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation posts for the nightly close.
        ''' </summary>
        Public Function FindCargoCancellationByPeriod2(ByVal quantity As Integer) As List(Of CargoCancellationCalculatorRow)
            Dim result As New List(Of CargoCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.CARGO_CANCELLATION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cancellation archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoCancellationByStatus(ByVal countryCode As String) As List(Of CargoCancellationCalculatorRow)
            Dim result As New List(Of CargoCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.CARGO_CANCELLATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cancellation loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancellationNo3(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cancellation approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo cancellation allocates for sanction screening.
        ''' </summary>
        Public Function FindCargoCancellationByStatus2(ByVal approvedFlag As Boolean) As List(Of CargoCancellationCalculatorRow)
            Dim result As New List(Of CargoCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM dbo.CARGO_CANCELLATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cancellation recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As CargoCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
