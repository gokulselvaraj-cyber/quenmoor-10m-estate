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

    ''' <summary>Emea storage quote record as stored by the back office.</summary>
    Public Class EmeaStorageQuoteServiceRow
        Public Property QuoteNo As String
        Public Property StorageRef As String
        Public Property LineCount As Integer
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property TreatyRef As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Emea storage quote recalculates for the claims handler queue.
    ''' </summary>
    Public Class EmeaStorageQuoteService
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
        ''' Emea storage quote screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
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
        ''' Emea storage quote reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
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
        ''' Emea storage quote extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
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
        ''' Emea storage quote reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaStorageQuoteByStatus(ByVal grossAmount As Decimal) As List(Of EmeaStorageQuoteServiceRow)
            Dim result As New List(Of EmeaStorageQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, STORAGE_REF, LINE_COUNT, PORT_OF_DISCHARGE, GROSS_WEIGHT_KG FROM dbo.EMEA_STORAGE_QUOTE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage quote reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuoteNo2(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage quote posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea storage quote flags for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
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
        ''' Emea storage quote validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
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
        ''' Emea storage quote reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaStorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
