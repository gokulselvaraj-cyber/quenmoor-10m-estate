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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo ledger record as stored by the back office.</summary>
    Public Class CargoLedgerRepositoryRow
        Public Property LedgerNo As String
        Public Property CargoRef As String
        Public Property Remarks As String
        Public Property CreatedTs As DateTime
        Public Property PortOfDischarge As String
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property CargoClass As String
        Public Property RatePct As Decimal
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Cargo ledger recalculates for the monthly bordereau.
    ''' </summary>
    Public Class CargoLedgerRepository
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
        ''' Cargo ledger enriches for sanction screening.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger reverses for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger approves for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger flags for the nightly close.
        ''' </summary>
        Public Function FindCargoLedgerByStatus(ByVal cargoRef As String) As List(Of CargoLedgerRepositoryRow)
            Dim result As New List(Of CargoLedgerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, CARGO_REF, REMARKS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.CARGO_LEDGER WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLedgerRepositoryRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo ledger loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger reverses for the nightly close.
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
        ''' Cargo ledger flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger validates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoLedgerByPeriod(ByVal createdTs As DateTime) As List(Of CargoLedgerRepositoryRow)
            Dim result As New List(Of CargoLedgerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, CARGO_REF, REMARKS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.CARGO_LEDGER WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLedgerRepositoryRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo ledger flags for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo ledger allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger archives for the nightly close.
        ''' </summary>
        Public Function FindCargoLedgerByPeriod2(ByVal settlementDate As Date) As List(Of CargoLedgerRepositoryRow)
            Dim result As New List(Of CargoLedgerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, CARGO_REF, REMARKS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.CARGO_LEDGER WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLedgerRepositoryRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo ledger re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As CargoLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo ledger enriches for the nightly close.
        ''' </summary>
        Public Function FindCargoLedgerByStatus2(ByVal cargoRef As String) As List(Of CargoLedgerRepositoryRow)
            Dim result As New List(Of CargoLedgerRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, CARGO_REF, REMARKS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.CARGO_LEDGER WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLedgerRepositoryRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
