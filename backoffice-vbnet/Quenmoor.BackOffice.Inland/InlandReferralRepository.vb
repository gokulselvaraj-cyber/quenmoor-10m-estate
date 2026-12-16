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

    ''' <summary>Inland referral record as stored by the back office.</summary>
    Public Class InlandReferralRepositoryRow
        Public Property ReferralNo As String
        Public Property InlandRef As String
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property ExpiryDate As Date
        Public Property TaxAmount As Decimal
        Public Property CurrencyCode As String
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland referral reports on after the broker amends the slip.
    ''' </summary>
    Public Class InlandReferralRepository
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
        ''' Inland referral validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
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
        ''' Inland referral flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandReferralByStatus(ByVal taxAmount As Decimal) As List(Of InlandReferralRepositoryRow)
            Dim result As New List(Of InlandReferralRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.INLAND_REFERRAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReferralRepositoryRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland referral recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland referral reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As InlandReferralRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland referral approves before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland referral reconciles for the nightly close.
        ''' </summary>
        Public Function FindInlandReferralOpen(ByVal voyageRef As String) As List(Of InlandReferralRepositoryRow)
            Dim result As New List(Of InlandReferralRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.INLAND_REFERRAL WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReferralRepositoryRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland referral screens before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandReferralByPeriod(ByVal expiryDate As Date) As List(Of InlandReferralRepositoryRow)
            Dim result As New List(Of InlandReferralRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.INLAND_REFERRAL WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReferralRepositoryRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland referral flags for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandReferralByPeriod2(ByVal currencyCode As String) As List(Of InlandReferralRepositoryRow)
            Dim result As New List(Of InlandReferralRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.INLAND_REFERRAL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReferralRepositoryRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland referral archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland referral validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandReferralByBroker(ByVal perilCode As String) As List(Of InlandReferralRepositoryRow)
            Dim result As New List(Of InlandReferralRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.INLAND_REFERRAL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReferralRepositoryRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
