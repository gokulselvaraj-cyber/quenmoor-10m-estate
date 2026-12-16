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

    ''' <summary>Emea marine retrocession record as stored by the back office.</summary>
    Public Class EmeaMarineRetrocessionServiceRow
        Public Property RetrocessionNo As String
        Public Property MarineRef As String
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property GrossAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea marine retrocession re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaMarineRetrocessionService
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
        ''' Emea marine retrocession reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession flags for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine retrocession reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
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
        ''' Emea marine retrocession allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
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
        ''' Emea marine retrocession screens so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaMarineRetrocessionByStatus(ByVal marineRef As String) As List(Of EmeaMarineRetrocessionServiceRow)
            Dim result As New List(Of EmeaMarineRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, MARINE_REF, CREATED_TS, SETTLEMENT_DATE, TREATY_REF FROM dbo.EMEA_MARINE_RETROCESSION WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine retrocession allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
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
        ''' Emea marine retrocession extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea marine retrocession reports on when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine retrocession reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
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
        ''' Emea marine retrocession reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaMarineRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
