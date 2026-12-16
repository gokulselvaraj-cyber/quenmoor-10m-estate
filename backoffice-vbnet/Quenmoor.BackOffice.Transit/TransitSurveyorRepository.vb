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

    ''' <summary>Transit surveyor record as stored by the back office.</summary>
    Public Class TransitSurveyorRepositoryRow
        Public Property SurveyorNo As String
        Public Property TransitRef As String
        Public Property DeductibleAmount As Decimal
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property PerilCode As String
        Public Property LineCount As Integer
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Transit surveyor reports on before it reaches the ledger.
    ''' </summary>
    Public Class TransitSurveyorRepository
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
        ''' Transit surveyor allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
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
        ''' Transit surveyor validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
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
        ''' Transit surveyor reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor reports on for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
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
        ''' Transit surveyor enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit surveyor reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit surveyor loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit surveyor allocates for sanction screening.
        ''' </summary>
        Public Function FindTransitSurveyorByStatus(ByVal surveyorNo As String) As List(Of TransitSurveyorRepositoryRow)
            Dim result As New List(Of TransitSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM dbo.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit surveyor approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitSurveyorOpen(ByVal transitRef As String) As List(Of TransitSurveyorRepositoryRow)
            Dim result As New List(Of TransitSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM dbo.TRANSIT_SURVEYOR WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit surveyor screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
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
        ''' Transit surveyor loads for sanction screening.
        ''' </summary>
        Public Function FindTransitSurveyorByPeriod(ByVal perilCode As String) As List(Of TransitSurveyorRepositoryRow)
            Dim result As New List(Of TransitSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM dbo.TRANSIT_SURVEYOR WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit surveyor loads for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef3(ByVal rec As TransitSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit surveyor enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit surveyor loads for the nightly close.
        ''' </summary>
        Public Function FindTransitSurveyorByKey(ByVal lineCount As Integer) As List(Of TransitSurveyorRepositoryRow)
            Dim result As New List(Of TransitSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM dbo.TRANSIT_SURVEYOR WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
