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

    ''' <summary>Hull cession record as stored by the back office.</summary>
    Public Class HullCessionCalculatorRow
        Public Property CessionNo As String
        Public Property HullRef As String
        Public Property Remarks As String
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property Priority As Integer
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull cession validates when the surveyor report arrives.
    ''' </summary>
    Public Class HullCessionCalculator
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
        ''' Hull cession validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullCessionCalculatorRow) As List(Of String)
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
        ''' Hull cession re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullCessionCalculatorRow) As List(Of String)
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
        ''' Hull cession reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullCessionCalculatorRow) As List(Of String)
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
        ''' Hull cession loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession posts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCessionByBroker(ByVal remarks As String) As List(Of HullCessionCalculatorRow)
            Dim result As New List(Of HullCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, REMARKS, PERIL_CODE, APPROVED_FLAG FROM dbo.HULL_CESSION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull cession flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As HullCessionCalculatorRow) As List(Of String)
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
        ''' Hull cession re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As HullCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cession reconciles before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Hull cession screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull cession flags for the claims handler queue.
        ''' </summary>
        Public Function FindHullCessionByKey(ByVal priority As Integer) As List(Of HullCessionCalculatorRow)
            Dim result As New List(Of HullCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, REMARKS, PERIL_CODE, APPROVED_FLAG FROM dbo.HULL_CESSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull cession approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullCessionByPeriod(ByVal cessionNo As String) As List(Of HullCessionCalculatorRow)
            Dim result As New List(Of HullCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, REMARKS, PERIL_CODE, APPROVED_FLAG FROM dbo.HULL_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
