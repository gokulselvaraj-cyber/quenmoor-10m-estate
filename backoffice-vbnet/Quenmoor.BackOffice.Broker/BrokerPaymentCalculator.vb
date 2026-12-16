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

    ''' <summary>Broker payment record as stored by the back office.</summary>
    Public Class BrokerPaymentCalculatorRow
        Public Property PaymentNo As String
        Public Property BrokerRef As String
        Public Property PortOfLoading As String
        Public Property Quantity As Integer
        Public Property InsuredName As String
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property PerilCode As String
        Public Property PortOfDischarge As String
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Broker payment extracts for the claims handler queue.
    ''' </summary>
    Public Class BrokerPaymentCalculator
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
        ''' Broker payment screens for the nightly close.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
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
        ''' Broker payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment allocates for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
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
        ''' Broker payment enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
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
        ''' Broker payment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment extracts for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As BrokerPaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker payment reverses so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerPaymentOpen(ByVal countryCode As String) As List(Of BrokerPaymentCalculatorRow)
            Dim result As New List(Of BrokerPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM dbo.BROKER_PAYMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker payment screens for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker payment validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerPaymentByStatus(ByVal paymentNo As String) As List(Of BrokerPaymentCalculatorRow)
            Dim result As New List(Of BrokerPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM dbo.BROKER_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker payment enriches so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerPaymentByStatus2(ByVal insuredName As String) As List(Of BrokerPaymentCalculatorRow)
            Dim result As New List(Of BrokerPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM dbo.BROKER_PAYMENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker payment validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker payment reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker payment enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerPaymentByBroker(ByVal taxAmount As Decimal) As List(Of BrokerPaymentCalculatorRow)
            Dim result As New List(Of BrokerPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM dbo.BROKER_PAYMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker payment posts for sanction screening.
        ''' </summary>
        Public Function FindBrokerPaymentByPeriod(ByVal countryCode As String) As List(Of BrokerPaymentCalculatorRow)
            Dim result As New List(Of BrokerPaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, BROKER_REF, PORT_OF_LOADING, QUANTITY, INSURED_NAME FROM dbo.BROKER_PAYMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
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
