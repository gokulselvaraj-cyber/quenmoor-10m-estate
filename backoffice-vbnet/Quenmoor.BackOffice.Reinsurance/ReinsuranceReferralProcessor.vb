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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance referral record as stored by the back office.</summary>
    Public Class ReinsuranceReferralProcessorRow
        Public Property ReferralNo As String
        Public Property ReinsuranceRef As String
        Public Property GrossAmount As Decimal
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Reinsurance referral reverses for the claims handler queue.
    ''' </summary>
    Public Class ReinsuranceReferralProcessor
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
        ''' Reinsurance referral screens for the nightly close.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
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
        ''' Reinsurance referral re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance referral validates before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceReferralByPeriod(ByVal treatyRef As String) As List(Of ReinsuranceReferralProcessorRow)
            Dim result As New List(Of ReinsuranceReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM dbo.REINSURANCE_REFERRAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance referral screens for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance referral reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceReferralOpen(ByVal reinsuranceRef As String) As List(Of ReinsuranceReferralProcessorRow)
            Dim result As New List(Of ReinsuranceReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM dbo.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance referral enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance referral archives for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceReferralByPeriod2(ByVal reinsuranceRef As String) As List(Of ReinsuranceReferralProcessorRow)
            Dim result As New List(Of ReinsuranceReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM dbo.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
