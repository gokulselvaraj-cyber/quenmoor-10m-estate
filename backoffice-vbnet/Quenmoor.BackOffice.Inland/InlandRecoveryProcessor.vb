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

    ''' <summary>Inland recovery record as stored by the back office.</summary>
    Public Class InlandRecoveryProcessorRow
        Public Property RecoveryNo As String
        Public Property InlandRef As String
        Public Property CurrencyCode As String
        Public Property CountryCode As String
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property TaxAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property BrokerRef As String
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property ExpiryDate As Date
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Inland recovery recalculates for the quarter-end accrual.
    ''' </summary>
    Public Class InlandRecoveryProcessor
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
        ''' Inland recovery reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery posts for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery extracts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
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
        ''' Inland recovery allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As InlandRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland recovery screens for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland recovery reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandRecoveryByPeriod(ByVal inlandRef As String) As List(Of InlandRecoveryProcessorRow)
            Dim result As New List(Of InlandRecoveryProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM dbo.INLAND_RECOVERY WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRecoveryProcessorRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland recovery flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandRecoveryByPeriod2(ByVal remarks As String) As List(Of InlandRecoveryProcessorRow)
            Dim result As New List(Of InlandRecoveryProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM dbo.INLAND_RECOVERY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRecoveryProcessorRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
