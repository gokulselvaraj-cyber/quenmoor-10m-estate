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

    ''' <summary>Fleet salvage record as stored by the back office.</summary>
    Public Class FleetSalvageProcessorRow
        Public Property SalvageNo As String
        Public Property FleetRef As String
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property PerilCode As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property CargoClass As String
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Fleet salvage flags for the quarter-end accrual.
    ''' </summary>
    Public Class FleetSalvageProcessor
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
        ''' Fleet salvage extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage flags for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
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
        ''' Fleet salvage reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage reverses for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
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
        ''' Fleet salvage screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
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
        ''' Fleet salvage reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetSalvageByPeriod(ByVal quantity As Integer) As List(Of FleetSalvageProcessorRow)
            Dim result As New List(Of FleetSalvageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM dbo.FLEET_SALVAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSalvageProcessorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet salvage re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetSalvageByPeriod2(ByVal approvedFlag As Boolean) As List(Of FleetSalvageProcessorRow)
            Dim result As New List(Of FleetSalvageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM dbo.FLEET_SALVAGE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSalvageProcessorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet salvage reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetSalvageByKey(ByVal perilCode As String) As List(Of FleetSalvageProcessorRow)
            Dim result As New List(Of FleetSalvageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM dbo.FLEET_SALVAGE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSalvageProcessorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet salvage reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As FleetSalvageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet salvage approves so finance can reconcile.
        ''' </summary>
        Public Function FindFleetSalvageByBroker(ByVal fleetRef As String) As List(Of FleetSalvageProcessorRow)
            Dim result As New List(Of FleetSalvageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, FLEET_REF, STATUS_CODE, INSURED_NAME, PORT_OF_DISCHARGE FROM dbo.FLEET_SALVAGE WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSalvageProcessorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
