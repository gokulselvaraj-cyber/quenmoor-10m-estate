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

    ''' <summary>Fleet shipment record as stored by the back office.</summary>
    Public Class FleetShipmentCalculatorRow
        Public Property ShipmentNo As String
        Public Property FleetRef As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property StatusCode As String
        Public Property TaxAmount As Decimal
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ContactEmail As String
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Fleet shipment approves once the treaty year rolls over.
    ''' </summary>
    Public Class FleetShipmentCalculator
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
        ''' Fleet shipment enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment approves for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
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
        ''' Fleet shipment re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment reverses for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment reverses so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet shipment archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetShipmentByBroker(ByVal netAmount As Decimal) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As FleetShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment posts after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetShipmentByBroker2(ByVal portOfLoading As String) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment loads when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet shipment screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetShipmentOpen(ByVal statusCode As String) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment reports on for sanction screening.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet shipment validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet shipment reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetShipmentByPeriod(ByVal lienFlag As Boolean) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetShipmentByBroker3(ByVal contactEmail As String) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet shipment archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetShipmentByStatus(ByVal fleetRef As String) As List(Of FleetShipmentCalculatorRow)
            Dim result As New List(Of FleetShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet shipment reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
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
