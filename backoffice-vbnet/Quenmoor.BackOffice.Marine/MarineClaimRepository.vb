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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine claim record as stored by the back office.</summary>
    Public Class MarineClaimRepositoryRow
        Public Property ClaimNo As String
        Public Property MarineRef As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property Priority As Integer
        Public Property SurveyorRef As String
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Marine claim extracts when the surveyor report arrives.
    ''' </summary>
    Public Class MarineClaimRepository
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
        ''' Marine claim archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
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
        ''' Marine claim re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim screens for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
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
        ''' Marine claim enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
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
        ''' Marine claim re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineClaimByPeriod(ByVal remarks As String) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine claim reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim posts for sanction screening.
        ''' </summary>
        Public Function FindMarineClaimByBroker(ByVal marineRef As String) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine claim approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineClaimByKey(ByVal marineRef As String) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine claim flags after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineClaimByPeriod2(ByVal remarks As String) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine claim screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine claim reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineClaimByStatus(ByVal ratePct As Decimal) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine claim re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As MarineClaimRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim loads when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineClaimByBroker2(ByVal insuredName As String) As List(Of MarineClaimRepositoryRow)
            Dim result As New List(Of MarineClaimRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimRepositoryRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
