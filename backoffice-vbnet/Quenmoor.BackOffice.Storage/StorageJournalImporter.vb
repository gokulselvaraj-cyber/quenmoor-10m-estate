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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage journal record as stored by the back office.</summary>
    Public Class StorageJournalImporterRow
        Public Property JournalNo As String
        Public Property StorageRef As String
        Public Property SettlementDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property CargoClass As String
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Storage journal reports on for the monthly bordereau.
    ''' </summary>
    Public Class StorageJournalImporter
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
        ''' Storage journal allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal archives for the nightly close.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal enriches for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As StorageJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage journal enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageJournalOpen(ByVal portOfLoading As String) As List(Of StorageJournalImporterRow)
            Dim result As New List(Of StorageJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM dbo.STORAGE_JOURNAL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage journal reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage journal archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageJournalByBroker(ByVal journalNo As String) As List(Of StorageJournalImporterRow)
            Dim result As New List(Of StorageJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM dbo.STORAGE_JOURNAL WHERE JOURNAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", journalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage journal loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageJournalByStatus(ByVal approvedFlag As Boolean) As List(Of StorageJournalImporterRow)
            Dim result As New List(Of StorageJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, STORAGE_REF, SETTLEMENT_DATE, APPROVED_FLAG, REMARKS FROM dbo.STORAGE_JOURNAL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Remarks = rdr.GetString(4)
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
