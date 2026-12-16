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

    ''' <summary>Fleet instalment record as stored by the back office.</summary>
    Public Class FleetInstalmentProcessorRow
        Public Property InstalmentNo As String
        Public Property FleetRef As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property GrossAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Fleet instalment validates so finance can reconcile.
    ''' </summary>
    Public Class FleetInstalmentProcessor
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
        ''' Fleet instalment posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment allocates for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment posts for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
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
        ''' Fleet instalment reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment reverses for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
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
        ''' Fleet instalment loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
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
        ''' Fleet instalment screens after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInstalmentByBroker(ByVal quantity As Integer) As List(Of FleetInstalmentProcessorRow)
            Dim result As New List(Of FleetInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM dbo.FLEET_INSTALMENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet instalment flags after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInstalmentByStatus(ByVal sumInsured As Decimal) As List(Of FleetInstalmentProcessorRow)
            Dim result As New List(Of FleetInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM dbo.FLEET_INSTALMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet instalment posts for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As FleetInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet instalment enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetInstalmentByStatus2(ByVal fleetRef As String) As List(Of FleetInstalmentProcessorRow)
            Dim result As New List(Of FleetInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM dbo.FLEET_INSTALMENT WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet instalment screens before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetInstalmentByStatus3(ByVal fleetRef As String) As List(Of FleetInstalmentProcessorRow)
            Dim result As New List(Of FleetInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM dbo.FLEET_INSTALMENT WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
