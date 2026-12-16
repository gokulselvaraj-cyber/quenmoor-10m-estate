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

    ''' <summary>Project limit record as stored by the back office.</summary>
    Public Class ProjectLimitServiceRow
        Public Property LimitNo As String
        Public Property ProjectRef As String
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean
        Public Property SurveyorRef As String
        Public Property VoyageRef As String
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Project limit screens so finance can reconcile.
    ''' </summary>
    Public Class ProjectLimitService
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
        ''' Project limit validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit reports on for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectLimitServiceRow) As List(Of String)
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
        ''' Project limit archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectLimitServiceRow) As List(Of String)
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
        ''' Project limit flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project limit loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project limit flags so finance can reconcile.
        ''' </summary>
        Public Function FindProjectLimitOpen(ByVal lineCount As Integer) As List(Of ProjectLimitServiceRow)
            Dim result As New List(Of ProjectLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM dbo.PROJECT_LIMIT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project limit extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectLimitByPeriod(ByVal projectRef As String) As List(Of ProjectLimitServiceRow)
            Dim result As New List(Of ProjectLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM dbo.PROJECT_LIMIT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project limit approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project limit extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectLimitByBroker(ByVal netAmount As Decimal) As List(Of ProjectLimitServiceRow)
            Dim result As New List(Of ProjectLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM dbo.PROJECT_LIMIT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project limit archives for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As ProjectLimitServiceRow) As List(Of String)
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
        ''' Project limit re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project limit recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindProjectLimitByKey(ByVal portOfDischarge As String) As List(Of ProjectLimitServiceRow)
            Dim result As New List(Of ProjectLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM dbo.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project limit loads before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project limit re-rates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
