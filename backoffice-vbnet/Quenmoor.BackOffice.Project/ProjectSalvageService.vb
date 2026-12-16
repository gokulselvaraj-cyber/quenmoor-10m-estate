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

    ''' <summary>Project salvage record as stored by the back office.</summary>
    Public Class ProjectSalvageServiceRow
        Public Property SalvageNo As String
        Public Property ProjectRef As String
        Public Property SumInsured As Decimal
        Public Property Remarks As String
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property SurveyorRef As String
        Public Property StatusCode As String
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Project salvage reports on before it reaches the ledger.
    ''' </summary>
    Public Class ProjectSalvageService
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
        ''' Project salvage reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage validates for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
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
        ''' Project salvage loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectSalvageServiceRow) As List(Of String)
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
