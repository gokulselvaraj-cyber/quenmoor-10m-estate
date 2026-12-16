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

    ''' <summary>Fleet treaty record as stored by the back office.</summary>
    Public Class FleetTreatyCalculatorRow
        Public Property TreatyNo As String
        Public Property FleetRef As String
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property StatusCode As String
        Public Property TaxAmount As Decimal
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Fleet treaty screens for the monthly bordereau.
    ''' </summary>
    Public Class FleetTreatyCalculator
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
        ''' Fleet treaty validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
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
        ''' Fleet treaty flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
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
        ''' Fleet treaty recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetTreatyByKey(ByVal cargoClass As String) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetTreatyByStatus(ByVal statusCode As String) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet treaty reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetTreatyByBroker(ByVal reserveAmount As Decimal) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty archives after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetTreatyByPeriod(ByVal cargoClass As String) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetTreatyByStatus2(ByVal fleetRef As String) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetTreatyByStatus3(ByVal updatedTs As DateTime) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet treaty allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef3(ByVal rec As FleetTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet treaty enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet treaty approves so finance can reconcile.
        ''' </summary>
        Public Function FindFleetTreatyByKey2(ByVal updatedTs As DateTime) As List(Of FleetTreatyCalculatorRow)
            Dim result As New List(Of FleetTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, FLEET_REF, PRIORITY, UPDATED_TS, STATUS_CODE FROM dbo.FLEET_TREATY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetTreatyCalculatorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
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
