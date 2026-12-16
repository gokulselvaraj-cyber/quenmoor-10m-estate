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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability clause record as stored by the back office.</summary>
    Public Class LiabilityClauseRepositoryRow
        Public Property ClauseNo As String
        Public Property LiabilityRef As String
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Liability clause approves before it reaches the ledger.
    ''' </summary>
    Public Class LiabilityClauseRepository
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
        ''' Liability clause reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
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
        ''' Liability clause validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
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
        ''' Liability clause validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause approves for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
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
        ''' Liability clause reports on so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker(ByVal ratePct As Decimal) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause archives for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability clause allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker2(ByVal reserveAmount As Decimal) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause posts for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability clause loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityClauseByPeriod(ByVal currencyCode As String) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability clause loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateClauseNo2(ByVal rec As LiabilityClauseRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityClauseByPeriod2(ByVal insuredName As String) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause posts for sanction screening.
        ''' </summary>
        Public Function FindLiabilityClauseByStatus(ByVal currencyCode As String) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker3(ByVal reserveAmount As Decimal) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause screens for sanction screening.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker4(ByVal ratePct As Decimal) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause reports on for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityClauseByStatus2(ByVal insuredName As String) As List(Of LiabilityClauseRepositoryRow)
            Dim result As New List(Of LiabilityClauseRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseRepositoryRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability clause reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability clause reconciles when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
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
