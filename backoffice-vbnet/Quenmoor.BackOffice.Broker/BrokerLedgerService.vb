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

    ''' <summary>Broker ledger record as stored by the back office.</summary>
    Public Class BrokerLedgerServiceRow
        Public Property LedgerNo As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property TreatyRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Broker ledger recalculates for the monthly bordereau.
    ''' </summary>
    Public Class BrokerLedgerService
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
        ''' Broker ledger posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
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
        ''' Broker ledger posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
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
        ''' Broker ledger flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerLedgerOpen(ByVal treatyRef As String) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker ledger enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerLedgerByKey(ByVal expiryDate As Date) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker ledger recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As BrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker ledger allocates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker ledger allocates for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerLedgerByPeriod(ByVal cargoClass As String) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker ledger reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerLedgerByBroker(ByVal priority As Integer) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker ledger recalculates for the nightly close.
        ''' </summary>
        Public Function FindBrokerLedgerByBroker2(ByVal quantity As Integer) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker ledger posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerLedgerByBroker3(ByVal settlementDate As Date) As List(Of BrokerLedgerServiceRow)
            Dim result As New List(Of BrokerLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, BROKER_REF, NET_AMOUNT, QUANTITY, EXPIRY_DATE FROM dbo.BROKER_LEDGER WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
