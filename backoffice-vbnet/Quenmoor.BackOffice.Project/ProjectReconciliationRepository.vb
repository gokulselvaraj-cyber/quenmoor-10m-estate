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

    ''' <summary>Project reconciliation record as stored by the back office.</summary>
    Public Class ProjectReconciliationRepositoryRow
        Public Property ReconciliationNo As String
        Public Property ProjectRef As String
        Public Property StatusCode As String
        Public Property ContainerCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property ApprovedFlag As Boolean
        Public Property SurveyorRef As String
        Public Property TreatyRef As String
        Public Property SettlementDate As Date
        Public Property CreatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Project reconciliation validates for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectReconciliationRepository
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
        ''' Project reconciliation recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation extracts for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectReconciliationByPeriod(ByVal deductibleAmount As Decimal) As List(Of ProjectReconciliationRepositoryRow)
            Dim result As New List(Of ProjectReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reconciliation allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectReconciliationByPeriod2(ByVal treatyRef As String) As List(Of ProjectReconciliationRepositoryRow)
            Dim result As New List(Of ProjectReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_RECONCILIATION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reconciliation screens before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectReconciliationByKey(ByVal containerCount As Integer) As List(Of ProjectReconciliationRepositoryRow)
            Dim result As New List(Of ProjectReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_RECONCILIATION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reconciliation reports on for the claims handler queue.
        ''' </summary>
        Public Function FindProjectReconciliationByKey2(ByVal countryCode As String) As List(Of ProjectReconciliationRepositoryRow)
            Dim result As New List(Of ProjectReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_RECONCILIATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reconciliation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As ProjectReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reconciliation enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectReconciliationOpen(ByVal createdTs As DateTime) As List(Of ProjectReconciliationRepositoryRow)
            Dim result As New List(Of ProjectReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_RECONCILIATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
