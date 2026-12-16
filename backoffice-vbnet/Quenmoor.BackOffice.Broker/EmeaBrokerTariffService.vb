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

    ''' <summary>Emea broker tariff record as stored by the back office.</summary>
    Public Class EmeaBrokerTariffServiceRow
        Public Property TariffNo As String
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property GrossAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property Quantity As Integer
        Public Property LienFlag As Boolean
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Emea broker tariff reconciles for sanction screening.
    ''' </summary>
    Public Class EmeaBrokerTariffService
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
        ''' Emea broker tariff validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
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
        ''' Emea broker tariff validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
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
        ''' Emea broker tariff allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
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
        ''' Emea broker tariff extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker tariff reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker tariff extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaBrokerTariffByKey(ByVal lienFlag As Boolean) As List(Of EmeaBrokerTariffServiceRow)
            Dim result As New List(Of EmeaBrokerTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, BROKER_REF, VESSEL_NAME, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_TARIFF WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker tariff re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaBrokerTariffServiceRow) As List(Of String)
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
        ''' Emea broker tariff validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker tariff re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaBrokerTariffByStatus(ByVal reserveAmount As Decimal) As List(Of EmeaBrokerTariffServiceRow)
            Dim result As New List(Of EmeaBrokerTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, BROKER_REF, VESSEL_NAME, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_TARIFF WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker tariff approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerTariffByStatus2(ByVal grossWeightKg As Decimal) As List(Of EmeaBrokerTariffServiceRow)
            Dim result As New List(Of EmeaBrokerTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, BROKER_REF, VESSEL_NAME, GROSS_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_TARIFF WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker tariff re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
