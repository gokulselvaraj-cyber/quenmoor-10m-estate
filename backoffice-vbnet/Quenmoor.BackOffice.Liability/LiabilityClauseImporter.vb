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
    Public Class LiabilityClauseImporterRow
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
    ''' Liability clause enriches after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityClauseImporter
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
        ''' Liability clause screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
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
        ''' Liability clause loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker(ByVal insuredName As String) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability clause reverses for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Liability clause allocates for sanction screening.
        ''' </summary>
        Public Function FindLiabilityClauseByStatus(ByVal reserveAmount As Decimal) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityClauseOpen(ByVal statusCode As String) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause loads for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability clause reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityClauseOpen2(ByVal reserveAmount As Decimal) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityClauseOpen3(ByVal sumInsured As Decimal) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause reports on for the nightly close.
        ''' </summary>
        Public Function FindLiabilityClauseOpen4(ByVal currencyCode As String) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As LiabilityClauseImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability clause posts for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityClauseByBroker2(ByVal clauseNo As String) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE CLAUSE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", clauseNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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
        ''' Liability clause enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityClauseByPeriod(ByVal statusCode As String) As List(Of LiabilityClauseImporterRow)
            Dim result As New List(Of LiabilityClauseImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, LIABILITY_REF, SUM_INSURED, TREATY_REF, RESERVE_AMOUNT FROM dbo.LIABILITY_CLAUSE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityClauseImporterRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
