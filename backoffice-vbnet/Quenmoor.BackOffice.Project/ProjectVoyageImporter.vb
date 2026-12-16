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

    ''' <summary>Project voyage record as stored by the back office.</summary>
    Public Class ProjectVoyageImporterRow
        Public Property VoyageNo As String
        Public Property ProjectRef As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property GrossAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Project voyage reverses for sanction screening.
    ''' </summary>
    Public Class ProjectVoyageImporter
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
        ''' Project voyage flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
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
        ''' Project voyage recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage reconciles for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage posts for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As ProjectVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project voyage loads before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectVoyageByKey(ByVal approvedFlag As Boolean) As List(Of ProjectVoyageImporterRow)
            Dim result As New List(Of ProjectVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM dbo.PROJECT_VOYAGE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
