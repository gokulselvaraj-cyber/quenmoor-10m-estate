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

    ''' <summary>Broker quote record as stored by the back office.</summary>
    Public Class BrokerQuoteRepositoryRow
        Public Property QuoteNo As String
        Public Property BrokerRef As String
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property TreatyRef As String
        Public Property GrossAmount As Decimal
        Public Property Priority As Integer
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker quote extracts for the monthly bordereau.
    ''' </summary>
    Public Class BrokerQuoteRepository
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
        ''' Broker quote enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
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
        ''' Broker quote loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker quote reports on so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerQuoteByPeriod(ByVal priority As Integer) As List(Of BrokerQuoteRepositoryRow)
            Dim result As New List(Of BrokerQuoteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM dbo.BROKER_QUOTE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerQuoteRepositoryRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker quote archives once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker quote recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote validates for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerQuoteByPeriod2(ByVal netAmount As Decimal) As List(Of BrokerQuoteRepositoryRow)
            Dim result As New List(Of BrokerQuoteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM dbo.BROKER_QUOTE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerQuoteRepositoryRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker quote validates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker quote loads for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker quote archives for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerQuoteByPeriod3(ByVal quoteNo As String) As List(Of BrokerQuoteRepositoryRow)
            Dim result As New List(Of BrokerQuoteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM dbo.BROKER_QUOTE WHERE QUOTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quoteNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerQuoteRepositoryRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker quote reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker quote re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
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
        ''' Broker quote re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerQuoteByStatus(ByVal brokerRef As String) As List(Of BrokerQuoteRepositoryRow)
            Dim result As New List(Of BrokerQuoteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM dbo.BROKER_QUOTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerQuoteRepositoryRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker quote recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerQuoteByBroker(ByVal priority As Integer) As List(Of BrokerQuoteRepositoryRow)
            Dim result As New List(Of BrokerQuoteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM dbo.BROKER_QUOTE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerQuoteRepositoryRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker quote validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuoteNo2(ByVal rec As BrokerQuoteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
