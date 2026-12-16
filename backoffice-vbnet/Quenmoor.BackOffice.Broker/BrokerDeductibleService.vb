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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker deductible record as stored by the back office.</summary>
    Public Class BrokerDeductibleServiceRow
        Public Property DeductibleNo As String
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean
        Public Property CurrencyCode As String
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker deductible extracts after the broker amends the slip.
    ''' </summary>
    Public Class BrokerDeductibleService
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
        ''' Broker deductible recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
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
        ''' Broker deductible recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker deductible allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker deductible loads before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerDeductibleByStatus(ByVal currencyCode As String) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker deductible approves for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerDeductibleByStatus2(ByVal cancelledFlag As Boolean) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker deductible validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible reports on for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker deductible enriches when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker deductible reverses for the nightly close.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker deductible reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerDeductibleOpen(ByVal deductibleNo As String) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker deductible extracts so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker deductible screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible loads before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerDeductibleByPeriod(ByVal contactEmail As String) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker deductible validates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerDeductibleByKey(ByVal contactEmail As String) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker deductible loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible loads for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As BrokerDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker deductible allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerDeductibleByBroker(ByVal treatyRef As String) As List(Of BrokerDeductibleServiceRow)
            Dim result As New List(Of BrokerDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, BROKER_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CURRENCY_CODE FROM dbo.BROKER_DEDUCTIBLE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
