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

    ''' <summary>Emea fleet journal record as stored by the back office.</summary>
    Public Class EmeaFleetJournalServiceRow
        Public Property JournalNo As String
        Public Property FleetRef As String
        Public Property ExpiryDate As Date
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Emea fleet journal extracts when the vessel changes flag.
    ''' </summary>
    Public Class EmeaFleetJournalService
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
        ''' Emea fleet journal allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal archives for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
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
        ''' Emea fleet journal re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet journal extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As EmeaFleetJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
