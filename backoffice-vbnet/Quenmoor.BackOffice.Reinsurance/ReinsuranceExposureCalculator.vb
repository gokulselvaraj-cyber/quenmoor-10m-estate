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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance exposure record as stored by the back office.</summary>
    Public Class ReinsuranceExposureCalculatorRow
        Public Property ExposureNo As String
        Public Property ReinsuranceRef As String
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property SurveyorRef As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance exposure approves for sanction screening.
    ''' </summary>
    Public Class ReinsuranceExposureCalculator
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
        ''' Reinsurance exposure screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure reverses for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure approves for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure reports on for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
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
        ''' Reinsurance exposure reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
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
        ''' Reinsurance exposure re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As ReinsuranceExposureCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
