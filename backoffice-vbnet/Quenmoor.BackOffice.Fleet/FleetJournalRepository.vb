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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet journal record as stored by the back office.</summary>
    Public Class FleetJournalRepositoryRow
        Public Property JournalNo As String
        Public Property FleetRef As String
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property VesselName As String
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Fleet journal archives for the claims handler queue.
    ''' </summary>
    Public Class FleetJournalRepository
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
        ''' Fleet journal archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetJournalOpen(ByVal settlementDate As Date) As List(Of FleetJournalRepositoryRow)
            Dim result As New List(Of FleetJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet journal flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetJournalOpen2(ByVal effectiveDate As Date) As List(Of FleetJournalRepositoryRow)
            Dim result As New List(Of FleetJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet journal allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetJournalByBroker(ByVal approvedFlag As Boolean) As List(Of FleetJournalRepositoryRow)
            Dim result As New List(Of FleetJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet journal loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal approves before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet journal reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetJournalByKey(ByVal journalNo As String) As List(Of FleetJournalRepositoryRow)
            Dim result As New List(Of FleetJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE JOURNAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", journalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet journal recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet journal reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetJournalByBroker2(ByVal createdBy As String) As List(Of FleetJournalRepositoryRow)
            Dim result As New List(Of FleetJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet journal screens for sanction screening.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As FleetJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
