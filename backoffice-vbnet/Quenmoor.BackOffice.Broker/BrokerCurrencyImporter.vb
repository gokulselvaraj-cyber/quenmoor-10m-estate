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

    ''' <summary>Broker currency record as stored by the back office.</summary>
    Public Class BrokerCurrencyImporterRow
        Public Property CurrencyNo As String
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property CargoClass As String
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker currency reports on for sanction screening.
    ''' </summary>
    Public Class BrokerCurrencyImporter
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
        ''' Broker currency approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency approves for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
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
        ''' Broker currency archives for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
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
        ''' Broker currency re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency flags for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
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
        ''' Broker currency validates for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker currency flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker currency allocates for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerCurrencyByBroker(ByVal cargoClass As String) As List(Of BrokerCurrencyImporterRow)
            Dim result As New List(Of BrokerCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM dbo.BROKER_CURRENCY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker currency flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As BrokerCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker currency approves after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerCurrencyByStatus(ByVal quantity As Integer) As List(Of BrokerCurrencyImporterRow)
            Dim result As New List(Of BrokerCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, BROKER_REF, SETTLEMENT_DATE, NET_AMOUNT, QUANTITY FROM dbo.BROKER_CURRENCY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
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
