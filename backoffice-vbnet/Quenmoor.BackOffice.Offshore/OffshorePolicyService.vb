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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore policy record as stored by the back office.</summary>
    Public Class OffshorePolicyServiceRow
        Public Property PolicyNo As String
        Public Property OffshoreRef As String
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property ContainerCount As Integer
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property LineCount As Integer
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Offshore policy posts before it reaches the ledger.
    ''' </summary>
    Public Class OffshorePolicyService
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
        ''' Offshore policy screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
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
        ''' Offshore policy reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy approves for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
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
        ''' Offshore policy reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshorePolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy validates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshorePolicyByBroker(ByVal remarks As String) As List(Of OffshorePolicyServiceRow)
            Dim result As New List(Of OffshorePolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore policy posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore policy validates for the nightly close.
        ''' </summary>
        Public Function FindOffshorePolicyByKey(ByVal containerCount As Integer) As List(Of OffshorePolicyServiceRow)
            Dim result As New List(Of OffshorePolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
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
