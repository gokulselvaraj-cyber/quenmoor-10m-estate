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

    ''' <summary>Cargo shipment record as stored by the back office.</summary>
    Public Class CargoShipmentCalculatorRow
        Public Property ShipmentNo As String
        Public Property CargoRef As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Cargo shipment extracts for the quarter-end accrual.
    ''' </summary>
    Public Class CargoShipmentCalculator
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
        ''' Cargo shipment loads for sanction screening.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment loads for sanction screening.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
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
        ''' Cargo shipment reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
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
        ''' Cargo shipment reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoShipmentByBroker(ByVal remarks As String) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindCargoShipmentByPeriod(ByVal priority As Integer) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo shipment loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoShipmentOpen(ByVal priority As Integer) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment validates for sanction screening.
        ''' </summary>
        Public Function FindCargoShipmentOpen2(ByVal surveyorRef As String) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment reverses so finance can reconcile.
        ''' </summary>
        Public Function FindCargoShipmentByStatus(ByVal remarks As String) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment re-rates for sanction screening.
        ''' </summary>
        Public Function FindCargoShipmentByPeriod2(ByVal reserveAmount As Decimal) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo shipment reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo shipment validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As CargoShipmentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoShipmentByKey(ByVal containerCount As Integer) As List(Of CargoShipmentCalculatorRow)
            Dim result As New List(Of CargoShipmentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, CARGO_REF, LIEN_FLAG, CREATED_BY, RESERVE_AMOUNT FROM dbo.CARGO_SHIPMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoShipmentCalculatorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
