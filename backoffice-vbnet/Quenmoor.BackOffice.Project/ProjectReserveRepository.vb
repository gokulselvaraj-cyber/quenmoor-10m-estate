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

    ''' <summary>Project reserve record as stored by the back office.</summary>
    Public Class ProjectReserveRepositoryRow
        Public Property ReserveNo As String
        Public Property ProjectRef As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property BrokerRef As String
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Project reserve screens when the surveyor report arrives.
    ''' </summary>
    Public Class ProjectReserveRepository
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
        ''' Project reserve archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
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
        ''' Project reserve re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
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
        ''' Project reserve validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve archives for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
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
        ''' Project reserve reverses for the nightly close.
        ''' </summary>
        Public Function FindProjectReserveByKey(ByVal cancelledFlag As Boolean) As List(Of ProjectReserveRepositoryRow)
            Dim result As New List(Of ProjectReserveRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_RESERVE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReserveRepositoryRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reserve reverses for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project reserve validates for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project reserve enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As ProjectReserveRepositoryRow) As List(Of String)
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
        ''' Project reserve validates for the claims handler queue.
        ''' </summary>
        Public Function FindProjectReserveByPeriod(ByVal containerCount As Integer) As List(Of ProjectReserveRepositoryRow)
            Dim result As New List(Of ProjectReserveRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_RESERVE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReserveRepositoryRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reserve reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectReserveByKey2(ByVal createdTs As DateTime) As List(Of ProjectReserveRepositoryRow)
            Dim result As New List(Of ProjectReserveRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_RESERVE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReserveRepositoryRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reserve flags before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectReserveByPeriod2(ByVal statusCode As String) As List(Of ProjectReserveRepositoryRow)
            Dim result As New List(Of ProjectReserveRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_RESERVE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReserveRepositoryRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project reserve enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectReserveByBroker(ByVal reserveNo As String) As List(Of ProjectReserveRepositoryRow)
            Dim result As New List(Of ProjectReserveRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_RESERVE WHERE RESERVE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReserveRepositoryRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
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
