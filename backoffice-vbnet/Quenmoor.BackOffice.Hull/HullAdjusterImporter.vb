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

    ''' <summary>Hull adjuster record as stored by the back office.</summary>
    Public Class HullAdjusterImporterRow
        Public Property AdjusterNo As String
        Public Property HullRef As String
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property CreatedBy As String
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property GrossAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Hull adjuster reports on for the monthly bordereau.
    ''' </summary>
    Public Class HullAdjusterImporter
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
        ''' Hull adjuster reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster validates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster flags for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster approves for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateAdjusterNo2(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull adjuster allocates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull adjuster reports on for the claims handler queue.
        ''' </summary>
        Public Function FindHullAdjusterByBroker(ByVal createdBy As String) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster loads for sanction screening.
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
        ''' Hull adjuster reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullAdjusterByKey(ByVal priority As Integer) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullAdjusterOpen(ByVal hullRef As String) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindHullAdjusterByPeriod(ByVal perilCode As String) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindHullAdjusterByStatus(ByVal treatyRef As String) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As HullAdjusterImporterRow) As List(Of String)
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
        ''' Hull adjuster screens for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull adjuster re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindHullAdjusterByKey2(ByVal priority As Integer) As List(Of HullAdjusterImporterRow)
            Dim result As New List(Of HullAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.HULL_ADJUSTER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull adjuster reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateAdjusterNo3(ByVal rec As HullAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
