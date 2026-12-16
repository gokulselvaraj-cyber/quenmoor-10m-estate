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
    Public Class MarineClaimCalculatorRow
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
    ''' Marine claim approves when the surveyor report arrives.
    ''' </summary>
    Public Class MarineClaimCalculator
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
        ''' Marine claim allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim posts for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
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
        ''' Marine claim allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim approves for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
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
        ''' Marine claim extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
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
        ''' Marine claim allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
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
        ''' Marine claim reports on for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindMarineClaimByBroker(ByVal containerCount As Integer) As List(Of MarineClaimCalculatorRow)
            Dim result As New List(Of MarineClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimCalculatorRow()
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
        ''' Marine claim reports on for sanction screening.
        ''' </summary>
        Public Function FindMarineClaimByStatus(ByVal remarks As String) As List(Of MarineClaimCalculatorRow)
            Dim result As New List(Of MarineClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimCalculatorRow()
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
        ''' Marine claim allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineClaimByBroker2(ByVal grossWeightKg As Decimal) As List(Of MarineClaimCalculatorRow)
            Dim result As New List(Of MarineClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimCalculatorRow()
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
        ''' Marine claim recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineClaimOpen(ByVal priority As Integer) As List(Of MarineClaimCalculatorRow)
            Dim result As New List(Of MarineClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimCalculatorRow()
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
        ''' Marine claim approves when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine claim archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim reports on for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine claim re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine claim allocates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As MarineClaimCalculatorRow) As List(Of String)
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
        ''' Marine claim recalculates for sanction screening.
        ''' </summary>
        Public Function FindMarineClaimByStatus2(ByVal marineRef As String) As List(Of MarineClaimCalculatorRow)
            Dim result As New List(Of MarineClaimCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM dbo.MARINE_CLAIM WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineClaimCalculatorRow()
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
