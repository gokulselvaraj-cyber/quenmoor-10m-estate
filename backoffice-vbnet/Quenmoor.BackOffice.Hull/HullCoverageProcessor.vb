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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull coverage record as stored by the back office.</summary>
    Public Class HullCoverageProcessorRow
        Public Property CoverageNo As String
        Public Property HullRef As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property CurrencyCode As String
        Public Property RatePct As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Hull coverage extracts for the nightly close.
    ''' </summary>
    Public Class HullCoverageProcessor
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
        ''' Hull coverage extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage reports on for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullCoverageProcessorRow) As List(Of String)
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
        ''' Hull coverage allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage validates for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullCoverageProcessorRow) As List(Of String)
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
        ''' Hull coverage recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullCoverageProcessorRow) As List(Of String)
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
        ''' Hull coverage enriches for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullCoverageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull coverage flags before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCoverageByKey(ByVal ratePct As Decimal) As List(Of HullCoverageProcessorRow)
            Dim result As New List(Of HullCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM dbo.HULL_COVERAGE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull coverage posts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCoverageOpen(ByVal currencyCode As String) As List(Of HullCoverageProcessorRow)
            Dim result As New List(Of HullCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM dbo.HULL_COVERAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull coverage extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCoverageByPeriod(ByVal hullRef As String) As List(Of HullCoverageProcessorRow)
            Dim result As New List(Of HullCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM dbo.HULL_COVERAGE WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull coverage loads for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Hull coverage allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindHullCoverageByStatus(ByVal countryCode As String) As List(Of HullCoverageProcessorRow)
            Dim result As New List(Of HullCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM dbo.HULL_COVERAGE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull coverage extracts for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull coverage posts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCoverageByKey2(ByVal createdTs As DateTime) As List(Of HullCoverageProcessorRow)
            Dim result As New List(Of HullCoverageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM dbo.HULL_COVERAGE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCoverageProcessorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull coverage reports on for the nightly close.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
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
