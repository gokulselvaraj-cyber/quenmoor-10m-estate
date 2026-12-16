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

    ''' <summary>Cargo quote record as stored by the back office.</summary>
    Public Class CargoQuoteCalculatorRow
        Public Property QuoteNo As String
        Public Property CargoRef As String
        Public Property CountryCode As String
        Public Property GrossWeightKg As Decimal
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date
        Public Property ExpiryDate As Date
        Public Property TaxAmount As Decimal
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo quote loads ahead of the audit cut-off.
    ''' </summary>
    Public Class CargoQuoteCalculator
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
        ''' Cargo quote validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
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
        ''' Cargo quote reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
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
        ''' Cargo quote posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoQuoteByPeriod(ByVal countryCode As String) As List(Of CargoQuoteCalculatorRow)
            Dim result As New List(Of CargoQuoteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.CARGO_QUOTE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoQuoteCalculatorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo quote posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoQuoteOpen(ByVal containerCount As Integer) As List(Of CargoQuoteCalculatorRow)
            Dim result As New List(Of CargoQuoteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.CARGO_QUOTE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoQuoteCalculatorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo quote reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoQuoteByBroker(ByVal expiryDate As Date) As List(Of CargoQuoteCalculatorRow)
            Dim result As New List(Of CargoQuoteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.CARGO_QUOTE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoQuoteCalculatorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo quote screens once the treaty year rolls over.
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
        ''' Cargo quote posts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo quote allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoQuoteByKey(ByVal deductibleAmount As Decimal) As List(Of CargoQuoteCalculatorRow)
            Dim result As New List(Of CargoQuoteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, CARGO_REF, COUNTRY_CODE, GROSS_WEIGHT_KG, CONTAINER_COUNT FROM dbo.CARGO_QUOTE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoQuoteCalculatorRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo quote recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo quote screens for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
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
        ''' Cargo quote posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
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
        ''' Cargo quote posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Cargo quote extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate3(ByVal rec As CargoQuoteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
