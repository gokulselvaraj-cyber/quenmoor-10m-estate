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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project journal record as stored by the back office.</summary>
    Public Class EmeaProjectJournalServiceRow
        Public Property JournalNo As String
        Public Property ProjectRef As String
        Public Property CargoClass As String
        Public Property Priority As Integer
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea project journal screens before it reaches the ledger.
    ''' </summary>
    Public Class EmeaProjectJournalService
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
        ''' Emea project journal loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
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
        ''' Emea project journal re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal enriches for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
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
        ''' Emea project journal loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaProjectJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project journal posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectJournalByBroker(ByVal ratePct As Decimal) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaProjectJournalByPeriod(ByVal projectRef As String) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaProjectJournalByPeriod2(ByVal ratePct As Decimal) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal flags so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectJournalByPeriod3(ByVal countryCode As String) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaProjectJournalByPeriod4(ByVal currencyCode As String) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project journal recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectJournalOpen(ByVal priority As Integer) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project journal reverses for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectJournalByStatus(ByVal priority As Integer) As List(Of EmeaProjectJournalServiceRow)
            Dim result As New List(Of EmeaProjectJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CARGO_CLASS, PRIORITY, COUNTRY_CODE FROM dbo.EMEA_PROJECT_JOURNAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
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
