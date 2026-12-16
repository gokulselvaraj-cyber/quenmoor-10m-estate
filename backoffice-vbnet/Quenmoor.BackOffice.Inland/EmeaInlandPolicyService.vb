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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Emea inland policy record as stored by the back office.</summary>
    Public Class EmeaInlandPolicyServiceRow
        Public Property PolicyNo As String
        Public Property InlandRef As String
        Public Property GrossAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property VesselName As String
        Public Property CurrencyCode As String
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Emea inland policy approves after the broker amends the slip.
    ''' </summary>
    Public Class EmeaInlandPolicyService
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
        ''' Emea inland policy posts for sanction screening.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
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
        ''' Emea inland policy validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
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
        ''' Emea inland policy archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy reconciles for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland policy validates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaInlandPolicyByPeriod(ByVal grossAmount As Decimal) As List(Of EmeaInlandPolicyServiceRow)
            Dim result As New List(Of EmeaInlandPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, GROSS_AMOUNT, CREATED_TS, VESSEL_NAME FROM dbo.EMEA_INLAND_POLICY WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland policy validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy extracts for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandPolicyByPeriod2(ByVal deductibleAmount As Decimal) As List(Of EmeaInlandPolicyServiceRow)
            Dim result As New List(Of EmeaInlandPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, GROSS_AMOUNT, CREATED_TS, VESSEL_NAME FROM dbo.EMEA_INLAND_POLICY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland policy allocates for the nightly close.
        ''' </summary>
        Private Function ValidatePolicyNo2(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland policy loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As EmeaInlandPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
