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

    ''' <summary>Cargo depot record as stored by the back office.</summary>
    Public Class CargoDepotCalculatorRow
        Public Property DepotNo As String
        Public Property CargoRef As String
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Cargo depot enriches before it reaches the ledger.
    ''' </summary>
    Public Class CargoDepotCalculator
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
        ''' Cargo depot recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot posts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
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
        ''' Cargo depot posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reverses for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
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
        ''' Cargo depot archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot flags for sanction screening.
        ''' </summary>
        Public Function FindCargoDepotByKey(ByVal treatyRef As String) As List(Of CargoDepotCalculatorRow)
            Dim result As New List(Of CargoDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, CARGO_REF, PORT_OF_LOADING, RESERVE_AMOUNT, TREATY_REF FROM dbo.CARGO_DEPOT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo depot reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateDepotNo2(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot flags for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reports on for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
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
        ''' Cargo depot reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoDepotByBroker(ByVal cargoClass As String) As List(Of CargoDepotCalculatorRow)
            Dim result As New List(Of CargoDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, CARGO_REF, PORT_OF_LOADING, RESERVE_AMOUNT, TREATY_REF FROM dbo.CARGO_DEPOT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo depot screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As CargoDepotCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo depot loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo depot recalculates for sanction screening.
        ''' </summary>
        Public Function FindCargoDepotByBroker2(ByVal contactEmail As String) As List(Of CargoDepotCalculatorRow)
            Dim result As New List(Of CargoDepotCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, CARGO_REF, PORT_OF_LOADING, RESERVE_AMOUNT, TREATY_REF FROM dbo.CARGO_DEPOT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoDepotCalculatorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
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
