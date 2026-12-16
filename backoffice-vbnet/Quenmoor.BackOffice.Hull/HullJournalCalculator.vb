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

    ''' <summary>Hull journal record as stored by the back office.</summary>
    Public Class HullJournalCalculatorRow
        Public Property JournalNo As String
        Public Property HullRef As String
        Public Property TreatyRef As String
        Public Property SumInsured As Decimal
        Public Property ReserveAmount As Decimal
        Public Property CreatedBy As String
        Public Property BrokerRef As String
        Public Property CargoClass As String
        Public Property TaxAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Hull journal reconciles for the quarter-end accrual.
    ''' </summary>
    Public Class HullJournalCalculator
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
        ''' Hull journal allocates for the nightly close.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullJournalCalculatorRow) As List(Of String)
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
        ''' Hull journal flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullJournalCalculatorRow) As List(Of String)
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
        ''' Hull journal reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal screens for the claims handler queue.
        ''' </summary>
        Public Function FindHullJournalByStatus(ByVal treatyRef As String) As List(Of HullJournalCalculatorRow)
            Dim result As New List(Of HullJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalCalculatorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull journal archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullJournalByStatus2(ByVal reserveAmount As Decimal) As List(Of HullJournalCalculatorRow)
            Dim result As New List(Of HullJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalCalculatorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull journal archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As HullJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As HullJournalCalculatorRow) As List(Of String)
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
        ''' Hull journal posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull journal extracts for sanction screening.
        ''' </summary>
        Public Function FindHullJournalOpen(ByVal hullRef As String) As List(Of HullJournalCalculatorRow)
            Dim result As New List(Of HullJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalCalculatorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull journal reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull journal enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As HullJournalCalculatorRow) As List(Of String)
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
        ''' Hull journal validates for the nightly close.
        ''' </summary>
        Public Function FindHullJournalByKey(ByVal brokerRef As String) As List(Of HullJournalCalculatorRow)
            Dim result As New List(Of HullJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalCalculatorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
