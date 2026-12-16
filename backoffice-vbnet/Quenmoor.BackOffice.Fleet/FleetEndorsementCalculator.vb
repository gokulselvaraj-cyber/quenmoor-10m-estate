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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet endorsement record as stored by the back office.</summary>
    Public Class FleetEndorsementCalculatorRow
        Public Property EndorsementNo As String
        Public Property FleetRef As String
        Public Property SurveyorRef As String
        Public Property CargoClass As String
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property UpdatedTs As DateTime
        Public Property VoyageRef As String
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date
        Public Property LienFlag As Boolean
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Fleet endorsement allocates before it reaches the ledger.
    ''' </summary>
    Public Class FleetEndorsementCalculator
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
        ''' Fleet endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement posts for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement reports on for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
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
        ''' Fleet endorsement loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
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
        ''' Fleet endorsement reverses for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement validates for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement screens for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet endorsement screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
