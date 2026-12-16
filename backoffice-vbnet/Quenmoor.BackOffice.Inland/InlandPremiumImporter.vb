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

    ''' <summary>Inland premium record as stored by the back office.</summary>
    Public Class InlandPremiumImporterRow
        Public Property PremiumNo As String
        Public Property InlandRef As String
        Public Property DeductibleAmount As Decimal
        Public Property BrokerRef As String
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property TreatyRef As String
        Public Property GrossWeightKg As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Inland premium reconciles for the claims handler queue.
    ''' </summary>
    Public Class InlandPremiumImporter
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
        ''' Inland premium allocates for the nightly close.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandPremiumImporterRow) As List(Of String)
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
        ''' Inland premium validates for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium enriches for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium flags for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandPremiumImporterRow) As List(Of String)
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
        ''' Inland premium extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium screens before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland premium extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium validates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As InlandPremiumImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland premium re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandPremiumByKey(ByVal effectiveDate As Date) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium reconciles for sanction screening.
        ''' </summary>
        Public Function FindInlandPremiumByKey2(ByVal currencyCode As String) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland premium enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland premium reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland premium loads for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As InlandPremiumImporterRow) As List(Of String)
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
        ''' Inland premium validates after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandPremiumByStatus(ByVal currencyCode As String) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium enriches for the claims handler queue.
        ''' </summary>
        Public Function FindInlandPremiumByBroker(ByVal deductibleAmount As Decimal) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount4(ByVal rec As InlandPremiumImporterRow) As List(Of String)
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
        ''' Inland premium validates when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandPremiumByKey3(ByVal currencyCode As String) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandPremiumByPeriod(ByVal effectiveDate As Date) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland premium re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandPremiumByBroker2(ByVal inlandRef As String) As List(Of InlandPremiumImporterRow)
            Dim result As New List(Of InlandPremiumImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, BROKER_REF, EFFECTIVE_DATE FROM dbo.INLAND_PREMIUM WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPremiumImporterRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
