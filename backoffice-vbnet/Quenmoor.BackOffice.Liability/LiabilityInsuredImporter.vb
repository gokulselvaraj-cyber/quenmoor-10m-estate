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

    ''' <summary>Liability insured record as stored by the back office.</summary>
    Public Class LiabilityInsuredImporterRow
        Public Property InsuredNo As String
        Public Property LiabilityRef As String
        Public Property StatusCode As String
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CreatedBy As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Liability insured approves for the nightly close.
    ''' </summary>
    Public Class LiabilityInsuredImporter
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
        ''' Liability insured reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured enriches for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured flags for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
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
        ''' Liability insured reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured extracts for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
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
        ''' Liability insured recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability insured flags for the nightly close.
        ''' </summary>
        Public Function FindLiabilityInsuredByStatus(ByVal reserveAmount As Decimal) As List(Of LiabilityInsuredImporterRow)
            Dim result As New List(Of LiabilityInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM dbo.LIABILITY_INSURED WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability insured approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityInsuredByPeriod(ByVal lineCount As Integer) As List(Of LiabilityInsuredImporterRow)
            Dim result As New List(Of LiabilityInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM dbo.LIABILITY_INSURED WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability insured approves for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredNo2(ByVal rec As LiabilityInsuredImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability insured loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityInsuredByStatus2(ByVal lineCount As Integer) As List(Of LiabilityInsuredImporterRow)
            Dim result As New List(Of LiabilityInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM dbo.LIABILITY_INSURED WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability insured allocates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityInsuredByStatus3(ByVal grossWeightKg As Decimal) As List(Of LiabilityInsuredImporterRow)
            Dim result As New List(Of LiabilityInsuredImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, LIABILITY_REF, STATUS_CODE, TREATY_REF, LINE_COUNT FROM dbo.LIABILITY_INSURED WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInsuredImporterRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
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
