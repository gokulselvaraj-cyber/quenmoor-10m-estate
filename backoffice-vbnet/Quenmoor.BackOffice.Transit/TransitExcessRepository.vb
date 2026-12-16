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
    Public Class TransitExcessRepositoryRow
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
    ''' Transit excess reconciles when the surveyor report arrives.
    ''' </summary>
    Public Class TransitExcessRepository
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
        ''' Transit excess flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess allocates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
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
        ''' Transit excess extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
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
        ''' Transit excess recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess validates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess approves for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit excess approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitExcessOpen(ByVal updatedTs As DateTime) As List(Of TransitExcessRepositoryRow)
            Dim result As New List(Of TransitExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessRepositoryRow()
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
        ''' Transit excess validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitExcessByPeriod(ByVal effectiveDate As Date) As List(Of TransitExcessRepositoryRow)
            Dim result As New List(Of TransitExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessRepositoryRow()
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
        ''' Transit excess allocates when the vessel changes flag.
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
        ''' Transit excess reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As TransitExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit excess enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitExcessOpen2(ByVal deductibleAmount As Decimal) As List(Of TransitExcessRepositoryRow)
            Dim result As New List(Of TransitExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessRepositoryRow()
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
        ''' Transit excess extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitExcessByKey(ByVal excessNo As String) As List(Of TransitExcessRepositoryRow)
            Dim result As New List(Of TransitExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.TRANSIT_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExcessRepositoryRow()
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
        ''' Transit excess flags for the nightly close.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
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
