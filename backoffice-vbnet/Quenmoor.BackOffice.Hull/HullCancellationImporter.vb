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

    ''' <summary>Hull cancellation record as stored by the back office.</summary>
    Public Class HullCancellationImporterRow
        Public Property CancellationNo As String
        Public Property HullRef As String
        Public Property ContactEmail As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Hull cancellation approves for sanction screening.
    ''' </summary>
    Public Class HullCancellationImporter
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
        ''' Hull cancellation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation reports on for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullCancellationImporterRow) As List(Of String)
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
        ''' Hull cancellation flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullCancellationImporterRow) As List(Of String)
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
        ''' Hull cancellation enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullCancellationImporterRow) As List(Of String)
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
        ''' Hull cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullCancellationImporterRow) As List(Of String)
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
        ''' Hull cancellation posts for the claims handler queue.
        ''' </summary>
        Public Function FindHullCancellationOpen(ByVal approvedFlag As Boolean) As List(Of HullCancellationImporterRow)
            Dim result As New List(Of HullCancellationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM dbo.HULL_CANCELLATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCancellationImporterRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull cancellation validates for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As HullCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
