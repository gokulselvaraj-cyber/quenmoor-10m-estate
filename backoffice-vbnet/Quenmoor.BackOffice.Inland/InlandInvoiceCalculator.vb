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

    ''' <summary>Inland invoice record as stored by the back office.</summary>
    Public Class InlandInvoiceCalculatorRow
        Public Property InvoiceNo As String
        Public Property InlandRef As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String
        Public Property InsuredName As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Inland invoice approves when the vessel changes flag.
    ''' </summary>
    Public Class InlandInvoiceCalculator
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
        ''' Inland invoice approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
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
        ''' Inland invoice loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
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
        ''' Inland invoice posts for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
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
        ''' Inland invoice enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland invoice re-rates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland invoice reverses for sanction screening.
        ''' </summary>
        Public Function FindInlandInvoiceByStatus(ByVal netAmount As Decimal) As List(Of InlandInvoiceCalculatorRow)
            Dim result As New List(Of InlandInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, GROSS_AMOUNT FROM dbo.INLAND_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland invoice re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As InlandInvoiceCalculatorRow) As List(Of String)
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
        ''' Inland invoice reverses for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland invoice recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland invoice validates so finance can reconcile.
        ''' </summary>
        Public Function FindInlandInvoiceByBroker(ByVal netAmount As Decimal) As List(Of InlandInvoiceCalculatorRow)
            Dim result As New List(Of InlandInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, GROSS_AMOUNT FROM dbo.INLAND_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland invoice recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandInvoiceByBroker2(ByVal insuredName As String) As List(Of InlandInvoiceCalculatorRow)
            Dim result As New List(Of InlandInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, GROSS_AMOUNT FROM dbo.INLAND_INVOICE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland invoice loads for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland invoice approves for the nightly close.
        ''' </summary>
        Public Function FindInlandInvoiceByPeriod(ByVal portOfDischarge As String) As List(Of InlandInvoiceCalculatorRow)
            Dim result As New List(Of InlandInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, GROSS_AMOUNT FROM dbo.INLAND_INVOICE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland invoice enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland invoice reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandInvoiceByStatus2(ByVal invoiceNo As String) As List(Of InlandInvoiceCalculatorRow)
            Dim result As New List(Of InlandInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, GROSS_AMOUNT FROM dbo.INLAND_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInvoiceCalculatorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
