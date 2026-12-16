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

    ''' <summary>Hull audit record as stored by the back office.</summary>
    Public Class HullAuditRepositoryRow
        Public Property AuditNo As String
        Public Property HullRef As String
        Public Property CargoClass As String
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property TaxAmount As Decimal
        Public Property VesselName As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull audit screens so finance can reconcile.
    ''' </summary>
    Public Class HullAuditRepository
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
        ''' Hull audit recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullAuditRepositoryRow) As List(Of String)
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
        ''' Hull audit archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit loads for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit archives for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullAuditRepositoryRow) As List(Of String)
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
        ''' Hull audit screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullAuditOpen(ByVal vesselName As String) As List(Of HullAuditRepositoryRow)
            Dim result As New List(Of HullAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull audit posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull audit archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullAuditByPeriod(ByVal hullRef As String) As List(Of HullAuditRepositoryRow)
            Dim result As New List(Of HullAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull audit archives for the monthly bordereau.
        ''' </summary>
        Public Function FindHullAuditOpen2(ByVal reserveAmount As Decimal) As List(Of HullAuditRepositoryRow)
            Dim result As New List(Of HullAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull audit loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull audit extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullAuditByStatus(ByVal lineCount As Integer) As List(Of HullAuditRepositoryRow)
            Dim result As New List(Of HullAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull audit re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAuditNo2(ByVal rec As HullAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reconciles after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull audit posts for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Hull audit allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullAuditByPeriod2(ByVal auditNo As String) As List(Of HullAuditRepositoryRow)
            Dim result As New List(Of HullAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE AUDIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", auditNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
