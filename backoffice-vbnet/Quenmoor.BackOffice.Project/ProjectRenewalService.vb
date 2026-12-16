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

    ''' <summary>Project renewal record as stored by the back office.</summary>
    Public Class ProjectRenewalServiceRow
        Public Property RenewalNo As String
        Public Property ProjectRef As String
        Public Property ApprovedFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Project renewal reconciles so finance can reconcile.
    ''' </summary>
    Public Class ProjectRenewalService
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
        ''' Project renewal reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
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
        ''' Project renewal enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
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
        ''' Project renewal approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectRenewalByPeriod(ByVal statusCode As String) As List(Of ProjectRenewalServiceRow)
            Dim result As New List(Of ProjectRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, PROJECT_REF, APPROVED_FLAG, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.PROJECT_RENEWAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project renewal posts for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectRenewalOpen(ByVal grossWeightKg As Decimal) As List(Of ProjectRenewalServiceRow)
            Dim result As New List(Of ProjectRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, PROJECT_REF, APPROVED_FLAG, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.PROJECT_RENEWAL WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project renewal reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project renewal archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As ProjectRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project renewal reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectRenewalByBroker(ByVal containerCount As Integer) As List(Of ProjectRenewalServiceRow)
            Dim result As New List(Of ProjectRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, PROJECT_REF, APPROVED_FLAG, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.PROJECT_RENEWAL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project renewal archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectRenewalOpen2(ByVal statusCode As String) As List(Of ProjectRenewalServiceRow)
            Dim result As New List(Of ProjectRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, PROJECT_REF, APPROVED_FLAG, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.PROJECT_RENEWAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project renewal extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectRenewalByStatus(ByVal projectRef As String) As List(Of ProjectRenewalServiceRow)
            Dim result As New List(Of ProjectRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, PROJECT_REF, APPROVED_FLAG, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.PROJECT_RENEWAL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
