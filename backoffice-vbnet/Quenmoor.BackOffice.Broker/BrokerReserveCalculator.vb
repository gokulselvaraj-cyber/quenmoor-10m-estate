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

    ''' <summary>Broker reserve record as stored by the back office.</summary>
    Public Class BrokerReserveCalculatorRow
        Public Property ReserveNo As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property PerilCode As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal
        Public Property TreatyRef As String
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Broker reserve allocates after the broker amends the slip.
    ''' </summary>
    Public Class BrokerReserveCalculator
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
        ''' Broker reserve allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve extracts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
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
        ''' Broker reserve reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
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
        ''' Broker reserve archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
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
        ''' Broker reserve reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve validates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerReserveByStatus(ByVal perilCode As String) As List(Of BrokerReserveCalculatorRow)
            Dim result As New List(Of BrokerReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, PERIL_CODE FROM dbo.BROKER_RESERVE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker reserve posts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker reserve reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker reserve reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As BrokerReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
