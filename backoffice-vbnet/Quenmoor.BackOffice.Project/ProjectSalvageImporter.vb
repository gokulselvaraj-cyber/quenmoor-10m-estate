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
    Public Class ProjectSalvageImporterRow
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
    ''' Project salvage reports on after the broker amends the slip.
    ''' </summary>
    Public Class ProjectSalvageImporter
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
        ''' Project salvage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage posts for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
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
        ''' Project salvage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage loads for sanction screening.
        ''' </summary>
        Public Function FindProjectSalvageByKey(ByVal sumInsured As Decimal) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project salvage recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectSalvageByStatus(ByVal statusCode As String) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project salvage allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project salvage reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectSalvageOpen(ByVal statusCode As String) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project salvage enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSalvageNo2(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectSalvageByStatus2(ByVal projectRef As String) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project salvage recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectSalvageByKey2(ByVal approvedFlag As Boolean) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project salvage reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectSalvageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project salvage reverses once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project salvage extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectSalvageByPeriod(ByVal surveyorRef As String) As List(Of ProjectSalvageImporterRow)
            Dim result As New List(Of ProjectSalvageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM dbo.PROJECT_SALVAGE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSalvageImporterRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
