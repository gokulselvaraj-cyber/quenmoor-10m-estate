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

    ''' <summary>Project condition record as stored by the back office.</summary>
    Public Class ProjectConditionRepositoryRow
        Public Property ConditionNo As String
        Public Property ProjectRef As String
        Public Property StatusCode As String
        Public Property PortOfDischarge As String
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date
        Public Property InsuredName As String
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Project condition enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class ProjectConditionRepository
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
        ''' Project condition screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition archives for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition extracts for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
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
        ''' Project condition reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project condition reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectConditionByKey(ByVal priority As Integer) As List(Of ProjectConditionRepositoryRow)
            Dim result As New List(Of ProjectConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, PROJECT_REF, STATUS_CODE, PORT_OF_DISCHARGE, CREATED_BY FROM dbo.PROJECT_CONDITION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project condition screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectConditionByPeriod(ByVal perilCode As String) As List(Of ProjectConditionRepositoryRow)
            Dim result As New List(Of ProjectConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, PROJECT_REF, STATUS_CODE, PORT_OF_DISCHARGE, CREATED_BY FROM dbo.PROJECT_CONDITION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
