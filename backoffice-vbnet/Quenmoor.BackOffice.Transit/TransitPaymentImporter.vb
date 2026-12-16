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
    Public Class TransitPaymentImporterRow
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
    ''' Transit payment reconciles for sanction screening.
    ''' </summary>
    Public Class TransitPaymentImporter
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
        ''' Transit payment extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitPaymentImporterRow) As List(Of String)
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
        ''' Transit payment approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment flags for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitPaymentImporterRow) As List(Of String)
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
        ''' Transit payment posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitPaymentImporterRow) As List(Of String)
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
        ''' Transit payment posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitPaymentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit payment archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitPaymentImporterRow) As List(Of String)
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
        ''' Transit payment enriches for the nightly close.
        ''' </summary>
        Public Function FindTransitPaymentOpen(ByVal voyageRef As String) As List(Of TransitPaymentImporterRow)
            Dim result As New List(Of TransitPaymentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentImporterRow()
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
        ''' Transit payment allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitPaymentByBroker(ByVal settlementDate As Date) As List(Of TransitPaymentImporterRow)
            Dim result As New List(Of TransitPaymentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, TRANSIT_REF, BROKER_REF, RESERVE_AMOUNT, PORT_OF_DISCHARGE FROM dbo.TRANSIT_PAYMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPaymentImporterRow()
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
