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

    ''' <summary>Broker invoice record as stored by the back office.</summary>
    Public Class BrokerInvoiceCalculatorRow
        Public Property InvoiceNo As String
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property CurrencyCode As String
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property ApprovedFlag As Boolean
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Broker invoice enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerInvoiceCalculator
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
        ''' Broker invoice reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice flags for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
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
        ''' Broker invoice reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice extracts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice approves for the nightly close.
        ''' </summary>
        Public Function FindBrokerInvoiceOpen(ByVal approvedFlag As Boolean) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker invoice archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerInvoiceByPeriod(ByVal approvedFlag As Boolean) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker invoice enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerInvoiceByPeriod2(ByVal updatedTs As DateTime) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker invoice loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As BrokerInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker invoice flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerInvoiceByBroker(ByVal grossAmount As Decimal) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker invoice validates before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerInvoiceByKey(ByVal approvedFlag As Boolean) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker invoice screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerInvoiceOpen2(ByVal updatedTs As DateTime) As List(Of BrokerInvoiceCalculatorRow)
            Dim result As New List(Of BrokerInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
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
