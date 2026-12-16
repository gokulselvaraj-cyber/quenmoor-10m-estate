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

    ''' <summary>Emea marine recovery record as stored by the back office.</summary>
    Public Class EmeaMarineRecoveryServiceRow
        Public Property RecoveryNo As String
        Public Property MarineRef As String
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Emea marine recovery reports on for sanction screening.
    ''' </summary>
    Public Class EmeaMarineRecoveryService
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
        ''' Emea marine recovery screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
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
        ''' Emea marine recovery extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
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
        ''' Emea marine recovery flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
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
        ''' Emea marine recovery re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRecoveryNo2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery allocates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaMarineRecoveryByStatus(ByVal sumInsured As Decimal) As List(Of EmeaMarineRecoveryServiceRow)
            Dim result As New List(Of EmeaMarineRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, MARINE_REF, SUM_INSURED, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_MARINE_RECOVERY WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine recovery screens for the nightly close.
        ''' </summary>
        Public Function FindEmeaMarineRecoveryByStatus2(ByVal createdTs As DateTime) As List(Of EmeaMarineRecoveryServiceRow)
            Dim result As New List(Of EmeaMarineRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, MARINE_REF, SUM_INSURED, NET_AMOUNT, INSURED_NAME FROM dbo.EMEA_MARINE_RECOVERY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine recovery flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine recovery reports on for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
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
        ''' Emea marine recovery reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine recovery extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaMarineRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
