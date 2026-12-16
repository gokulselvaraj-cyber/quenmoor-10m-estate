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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine condition record as stored by the back office.</summary>
    Public Class MarineConditionProcessorRow
        Public Property ConditionNo As String
        Public Property MarineRef As String
        Public Property Quantity As Integer
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property PerilCode As String
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Marine condition posts for the nightly close.
    ''' </summary>
    Public Class MarineConditionProcessor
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
        ''' Marine condition extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As MarineConditionProcessorRow) As List(Of String)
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
        ''' Marine condition recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineConditionProcessorRow) As List(Of String)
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
        ''' Marine condition recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineConditionProcessorRow) As List(Of String)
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
        ''' Marine condition archives so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineConditionProcessorRow) As List(Of String)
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
        ''' Marine condition posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateConditionNo2(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineConditionByBroker(ByVal netAmount As Decimal) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition screens before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine condition extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineConditionByPeriod(ByVal createdTs As DateTime) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As MarineConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine condition archives when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineConditionByStatus(ByVal portOfDischarge As String) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine condition reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineConditionByKey(ByVal marineRef As String) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition validates for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineConditionByKey2(ByVal netAmount As Decimal) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine condition screens before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineConditionByStatus2(ByVal marineRef As String) As List(Of MarineConditionProcessorRow)
            Dim result As New List(Of MarineConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, MARINE_REF, QUANTITY, VOYAGE_REF, RESERVE_AMOUNT FROM dbo.MARINE_CONDITION WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine condition screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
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
