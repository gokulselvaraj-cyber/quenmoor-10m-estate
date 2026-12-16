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

    ''' <summary>Marine journal record as stored by the back office.</summary>
    Public Class MarineJournalRepositoryRow
        Public Property JournalNo As String
        Public Property MarineRef As String
        Public Property CountryCode As String
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property CurrencyCode As String
        Public Property StatusCode As String
        Public Property ApprovedFlag As Boolean
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Marine journal enriches after the broker amends the slip.
    ''' </summary>
    Public Class MarineJournalRepository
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
        ''' Marine journal loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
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
        ''' Marine journal reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal approves before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineJournalByPeriod(ByVal marineRef As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineJournalByStatus(ByVal marineRef As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine journal screens after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineJournalByPeriod2(ByVal statusCode As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine journal recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineJournalOpen(ByVal statusCode As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal reverses so finance can reconcile.
        ''' </summary>
        Public Function FindMarineJournalOpen2(ByVal countryCode As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As MarineJournalRepositoryRow) As List(Of String)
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
        ''' Marine journal reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine journal loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineJournalOpen3(ByVal createdTs As DateTime) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal allocates for the claims handler queue.
        ''' </summary>
        Public Function FindMarineJournalByStatus2(ByVal createdTs As DateTime) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineJournalOpen4(ByVal taxAmount As Decimal) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine journal allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineJournalByKey(ByVal statusCode As String) As List(Of MarineJournalRepositoryRow)
            Dim result As New List(Of MarineJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, MARINE_REF, COUNTRY_CODE, CREATED_TS, TAX_AMOUNT FROM dbo.MARINE_JOURNAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
