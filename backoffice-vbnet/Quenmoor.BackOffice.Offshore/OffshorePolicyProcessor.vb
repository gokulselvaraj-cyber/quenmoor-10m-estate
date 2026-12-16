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
    Public Class OffshorePolicyProcessorRow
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
    ''' Offshore policy re-rates when the vessel changes flag.
    ''' </summary>
    Public Class OffshorePolicyProcessor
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
        ''' Offshore policy reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy validates for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy posts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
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
        ''' Offshore policy posts for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshorePolicyByStatus(ByVal remarks As String) As List(Of OffshorePolicyProcessorRow)
            Dim result As New List(Of OffshorePolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyProcessorRow()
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
        ''' Offshore policy re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore policy posts after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshorePolicyOpen(ByVal approvedFlag As Boolean) As List(Of OffshorePolicyProcessorRow)
            Dim result As New List(Of OffshorePolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyProcessorRow()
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
        ''' Offshore policy reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshorePolicyByBroker(ByVal approvedFlag As Boolean) As List(Of OffshorePolicyProcessorRow)
            Dim result As New List(Of OffshorePolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyProcessorRow()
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
        ''' Offshore policy flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore policy archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore policy archives for sanction screening.
        ''' </summary>
        Public Function FindOffshorePolicyOpen2(ByVal perilCode As String) As List(Of OffshorePolicyProcessorRow)
            Dim result As New List(Of OffshorePolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, OFFSHORE_REF, REMARKS, SURVEYOR_REF, CONTAINER_COUNT FROM dbo.OFFSHORE_POLICY WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePolicyProcessorRow()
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
        ''' Offshore policy validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As OffshorePolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
