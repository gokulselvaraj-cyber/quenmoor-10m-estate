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
    Public Class FleetShipmentProcessorRow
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
    ''' Fleet shipment enriches before it reaches the ledger.
    ''' </summary>
    Public Class FleetShipmentProcessor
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
        ''' Fleet shipment reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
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
        ''' Fleet shipment recalculates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment posts for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet shipment posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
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
        ''' Fleet shipment archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet shipment extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetShipmentOpen(ByVal taxAmount As Decimal) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet shipment reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetShipmentByStatus(ByVal contactEmail As String) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment loads when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetShipmentByBroker(ByVal updatedTs As DateTime) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment archives before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetShipmentByPeriod(ByVal statusCode As String) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment screens when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet shipment re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetShipmentByKey(ByVal lienFlag As Boolean) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment posts so finance can reconcile.
        ''' </summary>
        Public Function FindFleetShipmentOpen2(ByVal lienFlag As Boolean) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetShipmentByStatus2(ByVal updatedTs As DateTime) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetShipmentByKey2(ByVal fleetRef As String) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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
        ''' Fleet shipment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As FleetShipmentProcessorRow) As List(Of String)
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
        ''' Fleet shipment reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetShipmentOpen3(ByVal lienFlag As Boolean) As List(Of FleetShipmentProcessorRow)
            Dim result As New List(Of FleetShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, FLEET_REF, SURVEYOR_REF, LIEN_FLAG, STATUS_CODE FROM dbo.FLEET_SHIPMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetShipmentProcessorRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
