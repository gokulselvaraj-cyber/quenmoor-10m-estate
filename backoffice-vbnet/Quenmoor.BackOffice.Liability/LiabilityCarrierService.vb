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

    ''' <summary>Liability carrier record as stored by the back office.</summary>
    Public Class LiabilityCarrierServiceRow
        Public Property CarrierNo As String
        Public Property LiabilityRef As String
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property TreatyRef As String
        Public Property CargoClass As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Liability carrier validates when the vessel changes flag.
    ''' </summary>
    Public Class LiabilityCarrierService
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
        ''' Liability carrier archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier flags for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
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
        ''' Liability carrier flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability carrier validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityCarrierByStatus(ByVal currencyCode As String) As List(Of LiabilityCarrierServiceRow)
            Dim result As New List(Of LiabilityCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM dbo.LIABILITY_CARRIER WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability carrier screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability carrier allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityCarrierByStatus2(ByVal portOfDischarge As String) As List(Of LiabilityCarrierServiceRow)
            Dim result As New List(Of LiabilityCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM dbo.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability carrier reports on for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityCarrierByStatus3(ByVal cargoClass As String) As List(Of LiabilityCarrierServiceRow)
            Dim result As New List(Of LiabilityCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM dbo.LIABILITY_CARRIER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
