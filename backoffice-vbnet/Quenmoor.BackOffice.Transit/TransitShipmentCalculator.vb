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

    ''' <summary>Transit shipment record as stored by the back office.</summary>
    Public Class TransitShipmentCalculatorRow
        Public Property ShipmentNo As String
        Public Property TransitRef As String
        Public Property VesselName As String
        Public Property SumInsured As Decimal
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Transit shipment reverses when the vessel changes flag.
    ''' </summary>
    Public Class TransitShipmentCalculator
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
        ''' Transit shipment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment enriches for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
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
        ''' Transit shipment allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment re-rates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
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
        ''' Transit shipment recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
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
        ''' Transit shipment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment enriches so finance can reconcile.
        ''' </summary>
        Public Function FindTransitShipmentByPeriod(ByVal transitRef As String) As List(Of TransitShipmentCalculatorRow)
            Dim result As New List(Of TransitShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit shipment validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit shipment flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit shipment reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit shipment reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitShipmentByStatus(ByVal transitRef As String) As List(Of TransitShipmentCalculatorRow)
            Dim result As New List(Of TransitShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit shipment loads for the nightly close.
        ''' </summary>
        Public Function FindTransitShipmentOpen(ByVal sumInsured As Decimal) As List(Of TransitShipmentCalculatorRow)
            Dim result As New List(Of TransitShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit shipment recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindTransitShipmentByBroker(ByVal ratePct As Decimal) As List(Of TransitShipmentCalculatorRow)
            Dim result As New List(Of TransitShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit shipment recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As TransitShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitShipmentByStatus2(ByVal deductibleAmount As Decimal) As List(Of TransitShipmentCalculatorRow)
            Dim result As New List(Of TransitShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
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
