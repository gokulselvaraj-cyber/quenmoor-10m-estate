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

    ''' <summary>Marine referral record as stored by the back office.</summary>
    Public Class MarineReferralServiceRow
        Public Property ReferralNo As String
        Public Property MarineRef As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property LienFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property StatusCode As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Marine referral posts for the claims handler queue.
    ''' </summary>
    Public Class MarineReferralService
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
        ''' Marine referral extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineReferralServiceRow) As List(Of String)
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
        ''' Marine referral reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineReferralServiceRow) As List(Of String)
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
        ''' Marine referral archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral approves for the claims handler queue.
        ''' </summary>
        Public Function FindMarineReferralOpen(ByVal settlementDate As Date) As List(Of MarineReferralServiceRow)
            Dim result As New List(Of MarineReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM dbo.MARINE_REFERRAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine referral re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineReferralByBroker(ByVal referralNo As String) As List(Of MarineReferralServiceRow)
            Dim result As New List(Of MarineReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM dbo.MARINE_REFERRAL WHERE REFERRAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", referralNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine referral reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineReferralByStatus(ByVal lienFlag As Boolean) As List(Of MarineReferralServiceRow)
            Dim result As New List(Of MarineReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM dbo.MARINE_REFERRAL WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine referral reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As MarineReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine referral reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineReferralByKey(ByVal statusCode As String) As List(Of MarineReferralServiceRow)
            Dim result As New List(Of MarineReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM dbo.MARINE_REFERRAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine referral enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
