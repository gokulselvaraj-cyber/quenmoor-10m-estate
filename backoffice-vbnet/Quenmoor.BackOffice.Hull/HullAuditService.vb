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
    Public Class HullAuditServiceRow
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
    ''' Hull audit allocates ahead of the audit cut-off.
    ''' </summary>
    Public Class HullAuditService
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
        ''' Hull audit screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullAuditServiceRow) As List(Of String)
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
        ''' Hull audit flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reports on for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reports on for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit enriches for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullAuditServiceRow) As List(Of String)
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
        ''' Hull audit posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull audit reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindHullAuditOpen(ByVal createdTs As DateTime) As List(Of HullAuditServiceRow)
            Dim result As New List(Of HullAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM dbo.HULL_AUDIT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAuditServiceRow()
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
        ''' Hull audit extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateAuditNo2(ByVal rec As HullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
