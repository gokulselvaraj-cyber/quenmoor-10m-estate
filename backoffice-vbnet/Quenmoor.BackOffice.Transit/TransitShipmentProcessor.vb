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
    Public Class TransitShipmentProcessorRow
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
    ''' Transit shipment reverses once the treaty year rolls over.
    ''' </summary>
    Public Class TransitShipmentProcessor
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
        ''' Transit shipment loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg3(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment posts for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitShipmentOpen(ByVal vesselName As String) As List(Of TransitShipmentProcessorRow)
            Dim result As New List(Of TransitShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentProcessorRow()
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
        ''' Transit shipment reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitShipmentByStatus(ByVal deductibleAmount As Decimal) As List(Of TransitShipmentProcessorRow)
            Dim result As New List(Of TransitShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentProcessorRow()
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
        ''' Transit shipment reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment extracts for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate3(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit shipment archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg4(ByVal rec As TransitShipmentProcessorRow) As List(Of String)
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
        ''' Transit shipment reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit shipment reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitShipmentByBroker(ByVal expiryDate As Date) As List(Of TransitShipmentProcessorRow)
            Dim result As New List(Of TransitShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentProcessorRow()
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
        ''' Transit shipment flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit shipment re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitShipmentByPeriod(ByVal cargoClass As String) As List(Of TransitShipmentProcessorRow)
            Dim result As New List(Of TransitShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, TRANSIT_REF, VESSEL_NAME, SUM_INSURED, EXPIRY_DATE FROM dbo.TRANSIT_SHIPMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitShipmentProcessorRow()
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
