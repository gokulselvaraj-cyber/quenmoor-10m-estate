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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo inspection record as stored by the back office.</summary>
    Public Class CargoInspectionServiceRow
        Public Property InspectionNo As String
        Public Property CargoRef As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property VesselName As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property StatusCode As String
        Public Property PortOfLoading As String
        Public Property Quantity As Integer
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Cargo inspection recalculates for the monthly bordereau.
    ''' </summary>
    Public Class CargoInspectionService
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
        ''' Cargo inspection validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection posts for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reports on for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoInspectionServiceRow) As List(Of String)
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
        ''' Cargo inspection re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection flags for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As CargoInspectionServiceRow) As List(Of String)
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
        ''' Cargo inspection reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoInspectionByBroker(ByVal deductibleAmount As Decimal) As List(Of CargoInspectionServiceRow)
            Dim result As New List(Of CargoInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.CARGO_INSPECTION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo inspection reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo inspection flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoInspectionByStatus(ByVal vesselName As String) As List(Of CargoInspectionServiceRow)
            Dim result As New List(Of CargoInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.CARGO_INSPECTION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo inspection approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As CargoInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo inspection flags before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoInspectionByPeriod(ByVal surveyorRef As String) As List(Of CargoInspectionServiceRow)
            Dim result As New List(Of CargoInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.CARGO_INSPECTION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo inspection enriches for sanction screening.
        ''' </summary>
        Public Function FindCargoInspectionByBroker2(ByVal currencyCode As String) As List(Of CargoInspectionServiceRow)
            Dim result As New List(Of CargoInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, CARGO_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.CARGO_INSPECTION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo inspection enriches for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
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
