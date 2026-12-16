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

    ''' <summary>Transit quote record as stored by the back office.</summary>
    Public Class TransitQuoteServiceRow
        Public Property QuoteNo As String
        Public Property TransitRef As String
        Public Property CreatedTs As DateTime
        Public Property StatusCode As String
        Public Property PerilCode As String
        Public Property SumInsured As Decimal
        Public Property CountryCode As String
        Public Property SurveyorRef As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Transit quote flags once the treaty year rolls over.
    ''' </summary>
    Public Class TransitQuoteService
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
        ''' Transit quote recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote flags for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit quote extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitQuoteServiceRow) As List(Of String)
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
        ''' Transit quote allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit quote reverses for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit quote posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitQuoteByPeriod(ByVal perilCode As String) As List(Of TransitQuoteServiceRow)
            Dim result As New List(Of TransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM dbo.TRANSIT_QUOTE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit quote reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitQuoteByPeriod2(ByVal countryCode As String) As List(Of TransitQuoteServiceRow)
            Dim result As New List(Of TransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM dbo.TRANSIT_QUOTE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit quote enriches for the nightly close.
        ''' </summary>
        Public Function FindTransitQuoteByStatus(ByVal perilCode As String) As List(Of TransitQuoteServiceRow)
            Dim result As New List(Of TransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM dbo.TRANSIT_QUOTE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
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
