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

    ''' <summary>Liability renewal record as stored by the back office.</summary>
    Public Class LiabilityRenewalRepositoryRow
        Public Property RenewalNo As String
        Public Property LiabilityRef As String
        Public Property BrokerRef As String
        Public Property CountryCode As String
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property PortOfLoading As String
        Public Property RatePct As Decimal
        Public Property StatusCode As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Liability renewal posts before it reaches the ledger.
    ''' </summary>
    Public Class LiabilityRenewalRepository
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
        ''' Liability renewal approves for sanction screening.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal approves for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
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
        ''' Liability renewal reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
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
        ''' Liability renewal loads for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal reports on for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability renewal approves for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityRenewalByBroker(ByVal deductibleAmount As Decimal) As List(Of LiabilityRenewalRepositoryRow)
            Dim result As New List(Of LiabilityRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM dbo.LIABILITY_RENEWAL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability renewal archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability renewal validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability renewal approves for sanction screening.
        ''' </summary>
        Public Function FindLiabilityRenewalByKey(ByVal countryCode As String) As List(Of LiabilityRenewalRepositoryRow)
            Dim result As New List(Of LiabilityRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM dbo.LIABILITY_RENEWAL WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability renewal reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityRenewalByStatus(ByVal renewalNo As String) As List(Of LiabilityRenewalRepositoryRow)
            Dim result As New List(Of LiabilityRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM dbo.LIABILITY_RENEWAL WHERE RENEWAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", renewalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability renewal enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability renewal allocates so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityRenewalByBroker2(ByVal renewalNo As String) As List(Of LiabilityRenewalRepositoryRow)
            Dim result As New List(Of LiabilityRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM dbo.LIABILITY_RENEWAL WHERE RENEWAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", renewalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability renewal screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRenewalNo2(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLiabilityRef3(ByVal rec As LiabilityRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability renewal reports on for sanction screening.
        ''' </summary>
        Public Function FindLiabilityRenewalOpen(ByVal currencyCode As String) As List(Of LiabilityRenewalRepositoryRow)
            Dim result As New List(Of LiabilityRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, LIABILITY_REF, BROKER_REF, COUNTRY_CODE, CONTAINER_COUNT FROM dbo.LIABILITY_RENEWAL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability renewal approves when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability renewal enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
