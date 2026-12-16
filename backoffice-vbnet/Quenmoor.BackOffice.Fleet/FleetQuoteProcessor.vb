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

    ''' <summary>Fleet quote record as stored by the back office.</summary>
    Public Class FleetQuoteProcessorRow
        Public Property QuoteNo As String
        Public Property FleetRef As String
        Public Property LineCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet quote reverses once the treaty year rolls over.
    ''' </summary>
    Public Class FleetQuoteProcessor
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
        ''' Fleet quote recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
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
        ''' Fleet quote allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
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
        ''' Fleet quote posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetQuoteProcessorRow) As List(Of String)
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
        ''' Fleet quote posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetQuoteByBroker(ByVal grossWeightKg As Decimal) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet quote approves for the nightly close.
        ''' </summary>
        Public Function FindFleetQuoteByPeriod(ByVal updatedTs As DateTime) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet quote flags for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet quote reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetQuoteByBroker2(ByVal lineCount As Integer) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet quote extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetQuoteByPeriod2(ByVal lineCount As Integer) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet quote flags for the monthly bordereau.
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
        ''' Fleet quote screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet quote loads when the surveyor report arrives.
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
        ''' Fleet quote archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetQuoteByStatus(ByVal lineCount As Integer) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet quote approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet quote extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet quote reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetQuoteByPeriod3(ByVal ratePct As Decimal) As List(Of FleetQuoteProcessorRow)
            Dim result As New List(Of FleetQuoteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteProcessorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
