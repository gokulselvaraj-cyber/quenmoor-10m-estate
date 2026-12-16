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

    ''' <summary>Fleet inspection record as stored by the back office.</summary>
    Public Class FleetInspectionServiceRow
        Public Property InspectionNo As String
        Public Property FleetRef As String
        Public Property ContainerCount As Integer
        Public Property RatePct As Decimal
        Public Property VoyageRef As String
        Public Property NetAmount As Decimal
        Public Property PortOfLoading As String
        Public Property ContactEmail As String
        Public Property SumInsured As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property PerilCode As String
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet inspection flags for sanction screening.
    ''' </summary>
    Public Class FleetInspectionService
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
        ''' Fleet inspection enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection flags for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetInspectionServiceRow) As List(Of String)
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
        ''' Fleet inspection screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInspectionByPeriod(ByVal reserveAmount As Decimal) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet inspection archives before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetInspectionByPeriod2(ByVal containerCount As Integer) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection loads for the nightly close.
        ''' </summary>
        Public Function FindFleetInspectionOpen(ByVal netAmount As Decimal) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As FleetInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet inspection re-rates for sanction screening.
        ''' </summary>
        Public Function FindFleetInspectionByPeriod3(ByVal grossWeightKg As Decimal) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection screens before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet inspection flags before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetInspectionByPeriod4(ByVal perilCode As String) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection posts when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetInspectionByStatus(ByVal sumInsured As Decimal) As List(Of FleetInspectionServiceRow)
            Dim result As New List(Of FleetInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, FLEET_REF, CONTAINER_COUNT, RATE_PCT, VOYAGE_REF FROM dbo.FLEET_INSPECTION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet inspection reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
