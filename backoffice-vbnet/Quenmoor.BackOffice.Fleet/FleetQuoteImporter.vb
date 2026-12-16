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
    Public Class FleetQuoteImporterRow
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
    ''' Fleet quote re-rates when the vessel changes flag.
    ''' </summary>
    Public Class FleetQuoteImporter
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
        ''' Fleet quote archives for the nightly close.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote approves for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetQuoteImporterRow) As List(Of String)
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
        ''' Fleet quote flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote archives for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetQuoteOpen(ByVal taxAmount As Decimal) As List(Of FleetQuoteImporterRow)
            Dim result As New List(Of FleetQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteImporterRow()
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
        ''' Fleet quote extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuoteNo2(ByVal rec As FleetQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet quote enriches for the claims handler queue.
        ''' </summary>
        Public Function FindFleetQuoteByBroker(ByVal grossWeightKg As Decimal) As List(Of FleetQuoteImporterRow)
            Dim result As New List(Of FleetQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteImporterRow()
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
        ''' Fleet quote reports on for sanction screening.
        ''' </summary>
        Public Function FindFleetQuoteByPeriod(ByVal ratePct As Decimal) As List(Of FleetQuoteImporterRow)
            Dim result As New List(Of FleetQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteImporterRow()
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
        ''' Fleet quote screens for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetQuoteByBroker2(ByVal lienFlag As Boolean) As List(Of FleetQuoteImporterRow)
            Dim result As New List(Of FleetQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteImporterRow()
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
        ''' Fleet quote screens for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet quote re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindFleetQuoteByKey(ByVal taxAmount As Decimal) As List(Of FleetQuoteImporterRow)
            Dim result As New List(Of FleetQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, FLEET_REF, LINE_COUNT, GROSS_WEIGHT_KG, UPDATED_TS FROM dbo.FLEET_QUOTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetQuoteImporterRow()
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
        ''' Fleet quote allocates for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
