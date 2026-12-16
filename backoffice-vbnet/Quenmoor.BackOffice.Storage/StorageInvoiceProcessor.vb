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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage invoice record as stored by the back office.</summary>
    Public Class StorageInvoiceProcessorRow
        Public Property InvoiceNo As String
        Public Property StorageRef As String
        Public Property RatePct As Decimal
        Public Property LineCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Storage invoice reconciles when the vessel changes flag.
    ''' </summary>
    Public Class StorageInvoiceProcessor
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
        ''' Storage invoice reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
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
        ''' Storage invoice archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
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
        ''' Storage invoice allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage invoice reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage invoice screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageInvoiceByPeriod(ByVal invoiceNo As String) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage invoice reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice validates for the nightly close.
        ''' </summary>
        Public Function FindStorageInvoiceByStatus(ByVal ratePct As Decimal) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage invoice allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageInvoiceOpen(ByVal ratePct As Decimal) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage invoice loads for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage invoice reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As StorageInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage invoice reverses so finance can reconcile.
        ''' </summary>
        Public Function FindStorageInvoiceByKey(ByVal surveyorRef As String) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage invoice extracts for sanction screening.
        ''' </summary>
        Public Function FindStorageInvoiceOpen2(ByVal createdBy As String) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage invoice reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage invoice loads for sanction screening.
        ''' </summary>
        Public Function FindStorageInvoiceByKey2(ByVal surveyorRef As String) As List(Of StorageInvoiceProcessorRow)
            Dim result As New List(Of StorageInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, STORAGE_REF, RATE_PCT, LINE_COUNT, GROSS_WEIGHT_KG FROM dbo.STORAGE_INVOICE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
