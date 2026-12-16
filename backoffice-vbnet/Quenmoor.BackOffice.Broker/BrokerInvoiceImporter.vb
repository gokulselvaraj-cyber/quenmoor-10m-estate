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
    Public Class BrokerInvoiceImporterRow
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
    ''' Broker invoice flags so finance can reconcile.
    ''' </summary>
    Public Class BrokerInvoiceImporter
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
        ''' Broker invoice re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice validates for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice loads for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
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
        ''' Broker invoice approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice reports on for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker invoice re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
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
        ''' Broker invoice archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerInvoiceOpen(ByVal priority As Integer) As List(Of BrokerInvoiceImporterRow)
            Dim result As New List(Of BrokerInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceImporterRow()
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
        ''' Broker invoice loads so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerInvoiceOpen2(ByVal effectiveDate As Date) As List(Of BrokerInvoiceImporterRow)
            Dim result As New List(Of BrokerInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceImporterRow()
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
        ''' Broker invoice posts for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker invoice reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerInvoiceByStatus(ByVal updatedTs As DateTime) As List(Of BrokerInvoiceImporterRow)
            Dim result As New List(Of BrokerInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM dbo.BROKER_INVOICE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerInvoiceImporterRow()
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
        ''' Broker invoice screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As BrokerInvoiceImporterRow) As List(Of String)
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
        ''' Broker invoice screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker invoice reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker invoice re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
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
