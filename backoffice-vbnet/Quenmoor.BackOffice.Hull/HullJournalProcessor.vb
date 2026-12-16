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
    Public Class HullJournalProcessorRow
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
    ''' Hull journal archives for the quarter-end accrual.
    ''' </summary>
    Public Class HullJournalProcessor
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
        ''' Hull journal allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullJournalProcessorRow) As List(Of String)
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
        ''' Hull journal flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullJournalProcessorRow) As List(Of String)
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
        ''' Hull journal extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal posts after the broker amends the slip.
        ''' </summary>
        Public Function FindHullJournalByKey(ByVal cargoClass As String) As List(Of HullJournalProcessorRow)
            Dim result As New List(Of HullJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalProcessorRow()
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
        ''' Hull journal posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As HullJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull journal validates when the vessel changes flag.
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
        ''' Hull journal posts for the nightly close.
        ''' </summary>
        Public Function FindHullJournalByPeriod(ByVal taxAmount As Decimal) As List(Of HullJournalProcessorRow)
            Dim result As New List(Of HullJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalProcessorRow()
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
        ''' Hull journal flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull journal reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullJournalOpen(ByVal reserveAmount As Decimal) As List(Of HullJournalProcessorRow)
            Dim result As New List(Of HullJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, HULL_REF, TREATY_REF, SUM_INSURED, RESERVE_AMOUNT FROM dbo.HULL_JOURNAL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullJournalProcessorRow()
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
