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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance clause record as stored by the back office.</summary>
    Public Class ReinsuranceClauseServiceRow
        Public Property ClauseNo As String
        Public Property ReinsuranceRef As String
        Public Property SettlementDate As Date
        Public Property Remarks As String
        Public Property BrokerRef As String
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance clause recalculates for the quarter-end accrual.
    ''' </summary>
    Public Class ReinsuranceClauseService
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
        ''' Reinsurance clause screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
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
        ''' Reinsurance clause approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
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
        ''' Reinsurance clause posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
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
        ''' Reinsurance clause extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause archives for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceClauseByPeriod(ByVal settlementDate As Date) As List(Of ReinsuranceClauseServiceRow)
            Dim result As New List(Of ReinsuranceClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM dbo.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance clause extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance clause re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance clause reverses for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceClauseByKey(ByVal portOfDischarge As String) As List(Of ReinsuranceClauseServiceRow)
            Dim result As New List(Of ReinsuranceClauseServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM dbo.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceClauseServiceRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance clause flags for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance clause screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateClauseNo2(ByVal rec As ReinsuranceClauseServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
