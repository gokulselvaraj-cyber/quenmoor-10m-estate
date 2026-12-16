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

    ''' <summary>Project depot record as stored by the back office.</summary>
    Public Class ProjectDepotServiceRow
        Public Property DepotNo As String
        Public Property ProjectRef As String
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property PerilCode As String
        Public Property VoyageRef As String
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Project depot reconciles so finance can reconcile.
    ''' </summary>
    Public Class ProjectDepotService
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
        ''' Project depot screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project depot allocates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot reports on for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectDepotServiceRow) As List(Of String)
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
        ''' Project depot approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ProjectDepotServiceRow) As List(Of String)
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
        ''' Project depot allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectDepotOpen(ByVal grossAmount As Decimal) As List(Of ProjectDepotServiceRow)
            Dim result As New List(Of ProjectDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, PROJECT_REF, APPROVED_FLAG, NET_AMOUNT, RESERVE_AMOUNT FROM dbo.PROJECT_DEPOT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project depot extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As ProjectDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project depot screens after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project depot validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectDepotByKey(ByVal voyageRef As String) As List(Of ProjectDepotServiceRow)
            Dim result As New List(Of ProjectDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, PROJECT_REF, APPROVED_FLAG, NET_AMOUNT, RESERVE_AMOUNT FROM dbo.PROJECT_DEPOT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project depot flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectDepotByStatus(ByVal voyageRef As String) As List(Of ProjectDepotServiceRow)
            Dim result As New List(Of ProjectDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, PROJECT_REF, APPROVED_FLAG, NET_AMOUNT, RESERVE_AMOUNT FROM dbo.PROJECT_DEPOT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project depot reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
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
