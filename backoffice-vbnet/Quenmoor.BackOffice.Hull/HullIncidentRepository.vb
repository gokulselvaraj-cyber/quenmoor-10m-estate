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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull incident record as stored by the back office.</summary>
    Public Class HullIncidentRepositoryRow
        Public Property IncidentNo As String
        Public Property HullRef As String
        Public Property CargoClass As String
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Hull incident reports on for the nightly close.
    ''' </summary>
    Public Class HullIncidentRepository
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
        ''' Hull incident extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull incident enriches for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull incident archives so finance can reconcile.
        ''' </summary>
        Public Function FindHullIncidentOpen(ByVal cancelledFlag As Boolean) As List(Of HullIncidentRepositoryRow)
            Dim result As New List(Of HullIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM dbo.HULL_INCIDENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull incident extracts so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull incident reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull incident recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindHullIncidentByKey(ByVal updatedTs As DateTime) As List(Of HullIncidentRepositoryRow)
            Dim result As New List(Of HullIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM dbo.HULL_INCIDENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull incident archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull incident posts when the vessel changes flag.
        ''' </summary>
        Public Function FindHullIncidentByPeriod(ByVal remarks As String) As List(Of HullIncidentRepositoryRow)
            Dim result As New List(Of HullIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM dbo.HULL_INCIDENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull incident enriches for sanction screening.
        ''' </summary>
        Public Function FindHullIncidentOpen2(ByVal incidentNo As String) As List(Of HullIncidentRepositoryRow)
            Dim result As New List(Of HullIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM dbo.HULL_INCIDENT WHERE INCIDENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", incidentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull incident reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As HullIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
