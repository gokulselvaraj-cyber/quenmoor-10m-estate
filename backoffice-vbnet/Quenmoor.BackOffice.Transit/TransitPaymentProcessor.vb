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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit payment record as stored by the back office.</summary>
    Public Class TransitPaymentProcessorRow
        Public Property PaymentNo As String
        Public Property TransitRef As String
        Public Property BrokerRef As String
        Public Property ReserveAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property CreatedBy As String
        Public Property VoyageRef As String
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal
        Public Property Quantity As Integer
        Public Property EffectiveDate As Date
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Transit payment reverses when the vessel changes flag.
    ''' </summary>
    Public Class TransitPaymentProcessor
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
        ''' Transit payment archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment posts for sanction screening.
        ''' </summary>
        Public Function FindTransitPaymentByStatus(ByVal settlementDate As Date) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit payment allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment archives for the claims handler queue.
        ''' </summary>
        Public Function FindTransitPaymentOpen(ByVal ratePct As Decimal) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit payment posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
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
        ''' Transit payment enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitPaymentByBroker(ByVal effectiveDate As Date) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit payment posts for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit payment screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit payment reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitPaymentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment enriches so finance can reconcile.
        ''' </summary>
        Public Function FindTransitPaymentOpen2(ByVal transitRef As String) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit payment approves before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitPaymentByPeriod(ByVal createdTs As DateTime) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit payment re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit payment posts so finance can reconcile.
        ''' </summary>
        Public Function FindTransitPaymentByBroker2(ByVal createdTs As DateTime) As List(Of TransitPaymentProcessorRow)
            Dim result As New List(Of TransitPaymentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentProcessorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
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
