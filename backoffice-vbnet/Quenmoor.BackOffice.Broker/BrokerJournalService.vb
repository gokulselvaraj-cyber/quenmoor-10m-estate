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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker journal record as stored by the back office.</summary>
    Public Class BrokerJournalServiceRow
        Public Property JournalNo As String
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property TreatyRef As String
        Public Property GrossWeightKg As Decimal
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Broker journal reconciles before it reaches the ledger.
    ''' </summary>
    Public Class BrokerJournalService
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
        ''' Broker journal posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal reverses for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerJournalServiceRow) As List(Of String)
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
        ''' Broker journal enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerJournalServiceRow) As List(Of String)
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
        ''' Broker journal posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerJournalServiceRow) As List(Of String)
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
        ''' Broker journal validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker journal reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker journal recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerJournalByStatus(ByVal lienFlag As Boolean) As List(Of BrokerJournalServiceRow)
            Dim result As New List(Of BrokerJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM dbo.BROKER_JOURNAL WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker journal re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerJournalByKey(ByVal grossWeightKg As Decimal) As List(Of BrokerJournalServiceRow)
            Dim result As New List(Of BrokerJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM dbo.BROKER_JOURNAL WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker journal approves after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerJournalByKey2(ByVal reserveAmount As Decimal) As List(Of BrokerJournalServiceRow)
            Dim result As New List(Of BrokerJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM dbo.BROKER_JOURNAL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker journal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef3(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker journal screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker journal enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerJournalByPeriod(ByVal treatyRef As String) As List(Of BrokerJournalServiceRow)
            Dim result As New List(Of BrokerJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, BROKER_REF, INSURED_NAME, TREATY_REF, GROSS_WEIGHT_KG FROM dbo.BROKER_JOURNAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker journal recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As BrokerJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
