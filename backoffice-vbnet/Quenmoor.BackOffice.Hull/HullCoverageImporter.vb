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

    ''' <summary>Hull coverage record as stored by the back office.</summary>
    Public Class HullCoverageImporterRow
        Public Property CoverageNo As String
        Public Property HullRef As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property CurrencyCode As String
        Public Property RatePct As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Hull coverage enriches for the claims handler queue.
    ''' </summary>
    Public Class HullCoverageImporter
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
        ''' Hull coverage archives for the nightly close.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage archives for sanction screening.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage validates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullCoverageImporterRow) As List(Of String)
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
        ''' Hull coverage allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
