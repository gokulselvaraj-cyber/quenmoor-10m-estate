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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project audit record as stored by the back office.</summary>
    Public Class ProjectAuditProcessorRow
        Public Property AuditNo As String
        Public Property ProjectRef As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property TreatyRef As String
        Public Property PerilCode As String
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Project audit allocates for the nightly close.
    ''' </summary>
    Public Class ProjectAuditProcessor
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
        ''' Project audit validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit allocates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project audit flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit screens for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project audit archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project audit screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectAuditProcessorRow) As List(Of String)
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
