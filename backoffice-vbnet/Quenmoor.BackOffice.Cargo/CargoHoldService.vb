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

    ''' <summary>Cargo hold record as stored by the back office.</summary>
    Public Class CargoHoldServiceRow
        Public Property HoldNo As String
        Public Property CargoRef As String
        Public Property ContainerCount As Integer
        Public Property LineCount As Integer
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Cargo hold validates for the claims handler queue.
    ''' </summary>
    Public Class CargoHoldService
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
        ''' Cargo hold approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoHoldServiceRow) As List(Of String)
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
        ''' Cargo hold enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoHoldServiceRow) As List(Of String)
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
        ''' Cargo hold loads for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoHoldServiceRow) As List(Of String)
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
        ''' Cargo hold enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo hold reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoHoldByBroker(ByVal cancelledFlag As Boolean) As List(Of CargoHoldServiceRow)
            Dim result As New List(Of CargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM dbo.CARGO_HOLD WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo hold screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoHoldByKey(ByVal ratePct As Decimal) As List(Of CargoHoldServiceRow)
            Dim result As New List(Of CargoHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM dbo.CARGO_HOLD WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo hold enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As CargoHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo hold reconciles for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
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
