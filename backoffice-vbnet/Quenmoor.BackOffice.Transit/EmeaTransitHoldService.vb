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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit hold record as stored by the back office.</summary>
    Public Class EmeaTransitHoldServiceRow
        Public Property HoldNo As String
        Public Property TransitRef As String
        Public Property CancelledFlag As Boolean
        Public Property RatePct As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property Remarks As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea transit hold screens before it reaches the ledger.
    ''' </summary>
    Public Class EmeaTransitHoldService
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
        ''' Emea transit hold enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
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
        ''' Emea transit hold re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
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
        ''' Emea transit hold archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitHoldByKey(ByVal ratePct As Decimal) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold enriches for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit hold reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit hold re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold approves after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitHoldByKey2(ByVal deductibleAmount As Decimal) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks3(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitHoldByPeriod(ByVal transitRef As String) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitHoldByBroker(ByVal holdNo As String) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE HOLD_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", holdNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold posts before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaTransitHoldByKey3(ByVal reserveAmount As Decimal) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold allocates for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit hold allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitHoldOpen(ByVal cancelledFlag As Boolean) As List(Of EmeaTransitHoldServiceRow)
            Dim result As New List(Of EmeaTransitHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, TRANSIT_REF, CANCELLED_FLAG, RATE_PCT, RESERVE_AMOUNT FROM dbo.EMEA_TRANSIT_HOLD WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitHoldServiceRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit hold posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit hold archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As EmeaTransitHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
