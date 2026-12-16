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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability invoice record as stored by the back office.</summary>
    Public Class EmeaLiabilityInvoiceServiceRow
        Public Property InvoiceNo As String
        Public Property LiabilityRef As String
        Public Property NetAmount As Decimal
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property LineCount As Integer
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property PortOfLoading As String
        Public Property SurveyorRef As String
        Public Property Remarks As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea liability invoice flags for sanction screening.
    ''' </summary>
    Public Class EmeaLiabilityInvoiceService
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
        ''' Emea liability invoice re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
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
        ''' Emea liability invoice re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice validates for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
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
        ''' Emea liability invoice archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice reconciles for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaLiabilityInvoiceByKey(ByVal netAmount As Decimal) As List(Of EmeaLiabilityInvoiceServiceRow)
            Dim result As New List(Of EmeaLiabilityInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, LIABILITY_REF, NET_AMOUNT, STATUS_CODE, QUANTITY FROM dbo.EMEA_LIABILITY_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability invoice validates for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability invoice reverses for the nightly close.
        ''' </summary>
        Public Function FindEmeaLiabilityInvoiceByPeriod(ByVal netAmount As Decimal) As List(Of EmeaLiabilityInvoiceServiceRow)
            Dim result As New List(Of EmeaLiabilityInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, LIABILITY_REF, NET_AMOUNT, STATUS_CODE, QUANTITY FROM dbo.EMEA_LIABILITY_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability invoice recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability invoice recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaLiabilityInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability invoice screens before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaLiabilityInvoiceByPeriod2(ByVal portOfLoading As String) As List(Of EmeaLiabilityInvoiceServiceRow)
            Dim result As New List(Of EmeaLiabilityInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, LIABILITY_REF, NET_AMOUNT, STATUS_CODE, QUANTITY FROM dbo.EMEA_LIABILITY_INVOICE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability invoice posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityInvoiceByKey2(ByVal netAmount As Decimal) As List(Of EmeaLiabilityInvoiceServiceRow)
            Dim result As New List(Of EmeaLiabilityInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, LIABILITY_REF, NET_AMOUNT, STATUS_CODE, QUANTITY FROM dbo.EMEA_LIABILITY_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability invoice reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaLiabilityInvoiceOpen(ByVal expiryDate As Date) As List(Of EmeaLiabilityInvoiceServiceRow)
            Dim result As New List(Of EmeaLiabilityInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, LIABILITY_REF, NET_AMOUNT, STATUS_CODE, QUANTITY FROM dbo.EMEA_LIABILITY_INVOICE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
