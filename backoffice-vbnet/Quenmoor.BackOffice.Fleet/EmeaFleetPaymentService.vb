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

    ''' <summary>Emea fleet payment record as stored by the back office.</summary>
    Public Class EmeaFleetPaymentServiceRow
        Public Property PaymentNo As String
        Public Property FleetRef As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property CargoClass As String
        Public Property Priority As Integer
        Public Property ReserveAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea fleet payment validates for the nightly close.
    ''' </summary>
    Public Class EmeaFleetPaymentService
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
        ''' Emea fleet payment validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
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
        ''' Emea fleet payment extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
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
        ''' Emea fleet payment reverses for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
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
        ''' Emea fleet payment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePaymentNo2(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet payment validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet payment validates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaFleetPaymentByBroker(ByVal reserveAmount As Decimal) As List(Of EmeaFleetPaymentServiceRow)
            Dim result As New List(Of EmeaFleetPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, CARGO_CLASS FROM dbo.EMEA_FLEET_PAYMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet payment extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetPaymentByBroker2(ByVal lineCount As Integer) As List(Of EmeaFleetPaymentServiceRow)
            Dim result As New List(Of EmeaFleetPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, CARGO_CLASS FROM dbo.EMEA_FLEET_PAYMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet payment re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaFleetPaymentByPeriod(ByVal netAmount As Decimal) As List(Of EmeaFleetPaymentServiceRow)
            Dim result As New List(Of EmeaFleetPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, CARGO_CLASS FROM dbo.EMEA_FLEET_PAYMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet payment approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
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
        ''' Emea fleet payment recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet payment reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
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
        ''' Emea fleet payment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaFleetPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet payment posts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaFleetPaymentByBroker3(ByVal priority As Integer) As List(Of EmeaFleetPaymentServiceRow)
            Dim result As New List(Of EmeaFleetPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, CARGO_CLASS FROM dbo.EMEA_FLEET_PAYMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet payment validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaFleetPaymentByStatus(ByVal createdTs As DateTime) As List(Of EmeaFleetPaymentServiceRow)
            Dim result As New List(Of EmeaFleetPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, FLEET_REF, LIEN_FLAG, LINE_COUNT, CARGO_CLASS FROM dbo.EMEA_FLEET_PAYMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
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
