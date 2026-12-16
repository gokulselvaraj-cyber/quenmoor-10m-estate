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

    ''' <summary>Transit clause record as stored by the back office.</summary>
    Public Class TransitClauseRepositoryRow
        Public Property ClauseNo As String
        Public Property TransitRef As String
        Public Property SurveyorRef As String
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property Priority As Integer
        Public Property ExpiryDate As Date
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Transit clause archives after the broker amends the slip.
    ''' </summary>
    Public Class TransitClauseRepository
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
        ''' Transit clause enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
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
        ''' Transit clause flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause allocates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Transit clause allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateClauseNo2(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause re-rates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit clause validates for the nightly close.
        ''' </summary>
        Private Function ValidateClauseNo3(ByVal rec As TransitClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit clause approves when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitClauseOpen(ByVal surveyorRef As String) As List(Of TransitClauseRepositoryRow)
            Dim result As New List(Of TransitClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM dbo.TRANSIT_CLAUSE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit clause reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitClauseOpen2(ByVal priority As Integer) As List(Of TransitClauseRepositoryRow)
            Dim result As New List(Of TransitClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM dbo.TRANSIT_CLAUSE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit clause allocates for sanction screening.
        ''' </summary>
        Public Function FindTransitClauseByPeriod(ByVal surveyorRef As String) As List(Of TransitClauseRepositoryRow)
            Dim result As New List(Of TransitClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM dbo.TRANSIT_CLAUSE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit clause reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitClauseByStatus(ByVal priority As Integer) As List(Of TransitClauseRepositoryRow)
            Dim result As New List(Of TransitClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM dbo.TRANSIT_CLAUSE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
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
