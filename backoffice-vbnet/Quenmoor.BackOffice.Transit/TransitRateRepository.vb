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

    ''' <summary>Transit rate record as stored by the back office.</summary>
    Public Class TransitRateRepositoryRow
        Public Property RateNo As String
        Public Property TransitRef As String
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Transit rate screens for the quarter-end accrual.
    ''' </summary>
    Public Class TransitRateRepository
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
        ''' Transit rate loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitRateRepositoryRow) As List(Of String)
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
        ''' Transit rate recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate approves for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitRateRepositoryRow) As List(Of String)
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
        ''' Transit rate approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit rate enriches for sanction screening.
        ''' </summary>
        Public Function FindTransitRateByKey(ByVal lineCount As Integer) As List(Of TransitRateRepositoryRow)
            Dim result As New List(Of TransitRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM dbo.TRANSIT_RATE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit rate allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitRateByStatus(ByVal sumInsured As Decimal) As List(Of TransitRateRepositoryRow)
            Dim result As New List(Of TransitRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM dbo.TRANSIT_RATE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit rate approves after the broker amends the slip.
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
        ''' Transit rate posts when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitRateByStatus2(ByVal effectiveDate As Date) As List(Of TransitRateRepositoryRow)
            Dim result As New List(Of TransitRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM dbo.TRANSIT_RATE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit rate enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit rate flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitRateByKey2(ByVal lineCount As Integer) As List(Of TransitRateRepositoryRow)
            Dim result As New List(Of TransitRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM dbo.TRANSIT_RATE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit rate enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
