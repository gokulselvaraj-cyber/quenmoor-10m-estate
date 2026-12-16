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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland currency record as stored by the back office.</summary>
    Public Class InlandCurrencyCalculatorRow
        Public Property CurrencyNo As String
        Public Property InlandRef As String
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Inland currency extracts for sanction screening.
    ''' </summary>
    Public Class InlandCurrencyCalculator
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
        ''' Inland currency reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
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
        ''' Inland currency enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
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
        ''' Inland currency reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland currency screens before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandCurrencyByStatus(ByVal effectiveDate As Date) As List(Of InlandCurrencyCalculatorRow)
            Dim result As New List(Of InlandCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM dbo.INLAND_CURRENCY WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland currency screens for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
