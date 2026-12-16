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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet container record as stored by the back office.</summary>
    Public Class FleetContainerProcessorRow
        Public Property ContainerNo As String
        Public Property FleetRef As String
        Public Property ContainerCount As Integer
        Public Property VesselName As String
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property CargoClass As String
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Fleet container recalculates ahead of the audit cut-off.
    ''' </summary>
    Public Class FleetContainerProcessor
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
        ''' Fleet container validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container approves for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container reconciles for the monthly bordereau.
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
        ''' Fleet container reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet container recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode3(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetContainerByBroker(ByVal containerNo As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE CONTAINER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet container extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet container loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetContainerByBroker2(ByVal countryCode As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet container re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetContainerByPeriod(ByVal vesselName As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet container reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode3(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container approves before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetContainerByStatus(ByVal cargoClass As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet container posts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetContainerByBroker3(ByVal portOfLoading As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet container validates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerNo2(ByVal rec As FleetContainerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet container posts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet container recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindFleetContainerOpen(ByVal perilCode As String) As List(Of FleetContainerProcessorRow)
            Dim result As New List(Of FleetContainerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, FLEET_REF, CONTAINER_COUNT, VESSEL_NAME, CURRENCY_CODE FROM dbo.FLEET_CONTAINER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetContainerProcessorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
