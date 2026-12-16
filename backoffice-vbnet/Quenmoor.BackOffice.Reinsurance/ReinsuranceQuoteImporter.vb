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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance quote record as stored by the back office.</summary>
    Public Class ReinsuranceQuoteImporterRow
        Public Property QuoteNo As String
        Public Property ReinsuranceRef As String
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property CurrencyCode As String
        Public Property NetAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property LineCount As Integer
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Reinsurance quote validates so finance can reconcile.
    ''' </summary>
    Public Class ReinsuranceQuoteImporter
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
        ''' Reinsurance quote allocates for the nightly close.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote flags for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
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
        ''' Reinsurance quote reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceQuoteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance quote flags when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceQuoteByPeriod(ByVal quoteNo As String) As List(Of ReinsuranceQuoteImporterRow)
            Dim result As New List(Of ReinsuranceQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM dbo.REINSURANCE_QUOTE WHERE QUOTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quoteNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceQuoteImporterRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance quote loads once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance quote loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance quote allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance quote allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceQuoteByStatus(ByVal containerCount As Integer) As List(Of ReinsuranceQuoteImporterRow)
            Dim result As New List(Of ReinsuranceQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM dbo.REINSURANCE_QUOTE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceQuoteImporterRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance quote allocates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceQuoteByBroker(ByVal expiryDate As Date) As List(Of ReinsuranceQuoteImporterRow)
            Dim result As New List(Of ReinsuranceQuoteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM dbo.REINSURANCE_QUOTE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceQuoteImporterRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
