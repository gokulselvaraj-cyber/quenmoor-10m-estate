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

    ''' <summary>Hull ledger record as stored by the back office.</summary>
    Public Class HullLedgerCalculatorRow
        Public Property LedgerNo As String
        Public Property HullRef As String
        Public Property Remarks As String
        Public Property SumInsured As Decimal
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Hull ledger extracts when the vessel changes flag.
    ''' </summary>
    Public Class HullLedgerCalculator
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
        ''' Hull ledger reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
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
        ''' Hull ledger allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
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
        ''' Hull ledger reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullLedgerOpen(ByVal remarks As String) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull ledger extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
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
        ''' Hull ledger loads for the claims handler queue.
        ''' </summary>
        Public Function FindHullLedgerOpen2(ByVal lineCount As Integer) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger approves for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull ledger reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindHullLedgerByKey(ByVal netAmount As Decimal) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount3(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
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
        ''' Hull ledger screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullLedgerByStatus(ByVal priority As Integer) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullLedgerByStatus2(ByVal cancelledFlag As Boolean) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullLedgerByBroker(ByVal ledgerNo As String) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE LEDGER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ledgerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull ledger screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLedgerNo2(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLedgerNo3(ByVal rec As HullLedgerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull ledger recalculates for the nightly close.
        ''' </summary>
        Public Function FindHullLedgerByBroker2(ByVal priority As Integer) As List(Of HullLedgerCalculatorRow)
            Dim result As New List(Of HullLedgerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM dbo.HULL_LEDGER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLedgerCalculatorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
