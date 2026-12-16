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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull statement record as stored by the back office.</summary>
    Public Class HullStatementImporterRow
        Public Property StatementNo As String
        Public Property HullRef As String
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Hull statement reconciles when the vessel changes flag.
    ''' </summary>
    Public Class HullStatementImporter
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
        ''' Hull statement loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullStatementImporterRow) As List(Of String)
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
        ''' Hull statement extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullStatementImporterRow) As List(Of String)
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
        ''' Hull statement approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
