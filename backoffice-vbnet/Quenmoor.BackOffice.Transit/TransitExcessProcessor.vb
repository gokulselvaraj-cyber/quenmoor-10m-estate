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

    ''' <summary>Transit excess record as stored by the back office.</summary>
    Public Class TransitExcessProcessorRow
        Public Property ExcessNo As String
        Public Property TransitRef As String
        Public Property InsuredName As String
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property CountryCode As String
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Transit excess recalculates before it reaches the ledger.
    ''' </summary>
    Public Class TransitExcessProcessor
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
        ''' Transit excess posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reverses for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reverses for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitExcessProcessorRow) As List(Of String)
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
        ''' Transit excess approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As TransitExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitExcessByPeriod(ByVal deductibleAmount As Decimal) As List(Of TransitExcessProcessorRow)
            Dim result As New List(Of TransitExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit excess re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As TransitExcessProcessorRow) As List(Of String)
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
        ''' Transit excess allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitExcessByStatus(ByVal countryCode As String) As List(Of TransitExcessProcessorRow)
            Dim result As New List(Of TransitExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit excess reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindTransitExcessByBroker(ByVal approvedFlag As Boolean) As List(Of TransitExcessProcessorRow)
            Dim result As New List(Of TransitExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit excess loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitExcessByBroker2(ByVal updatedTs As DateTime) As List(Of TransitExcessProcessorRow)
            Dim result As New List(Of TransitExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit excess posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitExcessByPeriod2(ByVal excessNo As String) As List(Of TransitExcessProcessorRow)
            Dim result As New List(Of TransitExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
