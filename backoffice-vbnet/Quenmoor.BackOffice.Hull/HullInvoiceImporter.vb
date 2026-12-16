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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull invoice record as stored by the back office.</summary>
    Public Class HullInvoiceImporterRow
        Public Property InvoiceNo As String
        Public Property HullRef As String
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ExpiryDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property CurrencyCode As String
        Public Property TaxAmount As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Hull invoice archives when the vessel changes flag.
    ''' </summary>
    Public Class HullInvoiceImporter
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
        ''' Hull invoice approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As HullInvoiceImporterRow) As List(Of String)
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
        ''' Hull invoice allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice validates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullInvoiceImporterRow) As List(Of String)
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
        ''' Hull invoice extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullInvoiceByKey(ByVal taxAmount As Decimal) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullInvoiceOpen(ByVal hullRef As String) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullInvoiceOpen2(ByVal approvedFlag As Boolean) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice validates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullInvoiceByBroker(ByVal approvedFlag As Boolean) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull invoice recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull invoice allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullInvoiceByStatus(ByVal updatedTs As DateTime) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull invoice reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindHullInvoiceOpen3(ByVal netAmount As Decimal) As List(Of HullInvoiceImporterRow)
            Dim result As New List(Of HullInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM dbo.HULL_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull invoice re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As HullInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
