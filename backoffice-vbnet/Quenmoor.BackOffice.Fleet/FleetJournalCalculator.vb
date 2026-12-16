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
    Public Class FleetJournalCalculatorRow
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
    ''' Fleet journal reverses when the surveyor report arrives.
    ''' </summary>
    Public Class FleetJournalCalculator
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
        ''' Fleet journal archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal allocates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal validates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal approves for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal archives for sanction screening.
        ''' </summary>
        Public Function FindFleetJournalByKey(ByVal vesselName As String) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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
        ''' Fleet journal archives when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetJournalByKey2(ByVal insuredName As String) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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
        ''' Fleet journal flags for sanction screening.
        ''' </summary>
        Public Function FindFleetJournalByKey3(ByVal createdBy As String) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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
        ''' Fleet journal re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetJournalByStatus(ByVal effectiveDate As Date) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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
        ''' Fleet journal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal screens for sanction screening.
        ''' </summary>
        Public Function FindFleetJournalByBroker(ByVal portOfDischarge As String) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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
        ''' Fleet journal approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As FleetJournalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet journal validates before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetJournalOpen(ByVal settlementDate As Date) As List(Of FleetJournalCalculatorRow)
            Dim result As New List(Of FleetJournalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM dbo.FLEET_JOURNAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetJournalCalculatorRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
