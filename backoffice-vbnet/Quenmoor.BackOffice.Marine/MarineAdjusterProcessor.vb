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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine adjuster record as stored by the back office.</summary>
    Public Class MarineAdjusterProcessorRow
        Public Property AdjusterNo As String
        Public Property MarineRef As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property TreatyRef As String
        Public Property SurveyorRef As String
        Public Property ReserveAmount As Decimal
        Public Property RatePct As Decimal
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Marine adjuster flags for sanction screening.
    ''' </summary>
    Public Class MarineAdjusterProcessor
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
        ''' Marine adjuster reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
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
        ''' Marine adjuster screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster loads for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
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
        ''' Marine adjuster loads for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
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
        ''' Marine adjuster reports on for the claims handler queue.
        ''' </summary>
        Public Function FindMarineAdjusterOpen(ByVal marineRef As String) As List(Of MarineAdjusterProcessorRow)
            Dim result As New List(Of MarineAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, MARINE_REF, CONTAINER_COUNT, CREATED_TS, TREATY_REF FROM dbo.MARINE_ADJUSTER WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine adjuster reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster reverses for sanction screening.
        ''' </summary>
        Public Function FindMarineAdjusterByKey(ByVal containerCount As Integer) As List(Of MarineAdjusterProcessorRow)
            Dim result As New List(Of MarineAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, MARINE_REF, CONTAINER_COUNT, CREATED_TS, TREATY_REF FROM dbo.MARINE_ADJUSTER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine adjuster screens before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine adjuster archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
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
        ''' Marine adjuster reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine adjuster flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef3(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineAdjusterByBroker(ByVal createdTs As DateTime) As List(Of MarineAdjusterProcessorRow)
            Dim result As New List(Of MarineAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, MARINE_REF, CONTAINER_COUNT, CREATED_TS, TREATY_REF FROM dbo.MARINE_ADJUSTER WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine adjuster reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef3(ByVal rec As MarineAdjusterProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine adjuster loads so finance can reconcile.
        ''' </summary>
        Public Function FindMarineAdjusterByKey2(ByVal createdTs As DateTime) As List(Of MarineAdjusterProcessorRow)
            Dim result As New List(Of MarineAdjusterProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, MARINE_REF, CONTAINER_COUNT, CREATED_TS, TREATY_REF FROM dbo.MARINE_ADJUSTER WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineAdjusterProcessorRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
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
