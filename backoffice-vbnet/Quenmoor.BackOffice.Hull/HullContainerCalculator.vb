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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull container record as stored by the back office.</summary>
    Public Class HullContainerCalculatorRow
        Public Property ContainerNo As String
        Public Property HullRef As String
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property VesselName As String
        Public Property GrossWeightKg As Decimal
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Hull container reports on after the broker amends the slip.
    ''' </summary>
    Public Class HullContainerCalculator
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
        ''' Hull container screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container allocates for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullContainerCalculatorRow) As List(Of String)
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
        ''' Hull container reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container archives for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullContainerCalculatorRow) As List(Of String)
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
        ''' Hull container posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container approves so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull container screens for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullContainerByStatus(ByVal portOfLoading As String) As List(Of HullContainerCalculatorRow)
            Dim result As New List(Of HullContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM dbo.HULL_CONTAINER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull container loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container validates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerNo2(ByVal rec As HullContainerCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull container reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullContainerByBroker(ByVal settlementDate As Date) As List(Of HullContainerCalculatorRow)
            Dim result As New List(Of HullContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM dbo.HULL_CONTAINER WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull container reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindHullContainerByBroker2(ByVal grossWeightKg As Decimal) As List(Of HullContainerCalculatorRow)
            Dim result As New List(Of HullContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM dbo.HULL_CONTAINER WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull container re-rates for the nightly close.
        ''' </summary>
        Public Function FindHullContainerByBroker3(ByVal treatyRef As String) As List(Of HullContainerCalculatorRow)
            Dim result As New List(Of HullContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM dbo.HULL_CONTAINER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull container reports on for sanction screening.
        ''' </summary>
        Public Function FindHullContainerByKey(ByVal contactEmail As String) As List(Of HullContainerCalculatorRow)
            Dim result As New List(Of HullContainerCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, HULL_REF, QUANTITY, CONTACT_EMAIL, VESSEL_NAME FROM dbo.HULL_CONTAINER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullContainerCalculatorRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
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
