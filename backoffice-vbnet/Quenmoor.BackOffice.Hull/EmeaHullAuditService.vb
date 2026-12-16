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

    ''' <summary>Emea hull audit record as stored by the back office.</summary>
    Public Class EmeaHullAuditServiceRow
        Public Property AuditNo As String
        Public Property HullRef As String
        Public Property CancelledFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property NetAmount As Decimal
        Public Property VoyageRef As String
        Public Property LineCount As Integer
        Public Property GrossAmount As Decimal
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Emea hull audit reconciles so finance can reconcile.
    ''' </summary>
    Public Class EmeaHullAuditService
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
        ''' Emea hull audit allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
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
        ''' Emea hull audit enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit posts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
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
        ''' Emea hull audit allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit approves for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaHullAuditByBroker(ByVal voyageRef As String) As List(Of EmeaHullAuditServiceRow)
            Dim result As New List(Of EmeaHullAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CANCELLED_FLAG, APPROVED_FLAG, CREATED_BY FROM dbo.EMEA_HULL_AUDIT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull audit approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaHullAuditByKey(ByVal voyageRef As String) As List(Of EmeaHullAuditServiceRow)
            Dim result As New List(Of EmeaHullAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CANCELLED_FLAG, APPROVED_FLAG, CREATED_BY FROM dbo.EMEA_HULL_AUDIT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull audit enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull audit extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaHullAuditByPeriod(ByVal netAmount As Decimal) As List(Of EmeaHullAuditServiceRow)
            Dim result As New List(Of EmeaHullAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CANCELLED_FLAG, APPROVED_FLAG, CREATED_BY FROM dbo.EMEA_HULL_AUDIT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull audit enriches for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullAuditByPeriod2(ByVal hullRef As String) As List(Of EmeaHullAuditServiceRow)
            Dim result As New List(Of EmeaHullAuditServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, HULL_REF, CANCELLED_FLAG, APPROVED_FLAG, CREATED_BY FROM dbo.EMEA_HULL_AUDIT WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullAuditServiceRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull audit allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateHullRef3(ByVal rec As EmeaHullAuditServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
