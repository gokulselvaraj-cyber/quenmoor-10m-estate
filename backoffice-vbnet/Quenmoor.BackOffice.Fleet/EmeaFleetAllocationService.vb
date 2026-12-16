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

    ''' <summary>Emea fleet allocation record as stored by the back office.</summary>
    Public Class EmeaFleetAllocationServiceRow
        Public Property AllocationNo As String
        Public Property FleetRef As String
        Public Property CreatedBy As String
        Public Property CargoClass As String
        Public Property VoyageRef As String
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property BrokerRef As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea fleet allocation archives before it reaches the ledger.
    ''' </summary>
    Public Class EmeaFleetAllocationService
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
        ''' Emea fleet allocation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaFleetAllocationOpen(ByVal cargoClass As String) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Emea fleet allocation posts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaFleetAllocationByStatus(ByVal createdTs As DateTime) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation validates for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaFleetAllocationByKey(ByVal createdBy As String) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet allocation allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetAllocationByKey2(ByVal fleetRef As String) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaFleetAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet allocation flags after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaFleetAllocationOpen2(ByVal createdTs As DateTime) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation archives so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaFleetAllocationByKey3(ByVal updatedTs As DateTime) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet allocation re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetAllocationByKey4(ByVal priority As Integer) As List(Of EmeaFleetAllocationServiceRow)
            Dim result As New List(Of EmeaFleetAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, FLEET_REF, CREATED_BY, CARGO_CLASS, VOYAGE_REF FROM dbo.EMEA_FLEET_ALLOCATION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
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
