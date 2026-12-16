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

    ''' <summary>Inland cancellation record as stored by the back office.</summary>
    Public Class InlandCancellationImporterRow
        Public Property CancellationNo As String
        Public Property InlandRef As String
        Public Property CreatedTs As DateTime
        Public Property InsuredName As String
        Public Property LineCount As Integer
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property TaxAmount As Decimal
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Inland cancellation archives so finance can reconcile.
    ''' </summary>
    Public Class InlandCancellationImporter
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
        ''' Inland cancellation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation screens for the nightly close.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation screens for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandCancellationImporterRow) As List(Of String)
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
        ''' Inland cancellation posts for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandCancellationImporterRow) As List(Of String)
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
        ''' Inland cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland cancellation posts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland cancellation allocates for the nightly close.
        ''' </summary>
        Public Function FindInlandCancellationByKey(ByVal cancellationNo As String) As List(Of InlandCancellationImporterRow)
            Dim result As New List(Of InlandCancellationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM dbo.INLAND_CANCELLATION WHERE CANCELLATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancellationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCancellationImporterRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cancellation validates for sanction screening.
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
        ''' Inland cancellation reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandCancellationOpen(ByVal ratePct As Decimal) As List(Of InlandCancellationImporterRow)
            Dim result As New List(Of InlandCancellationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM dbo.INLAND_CANCELLATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCancellationImporterRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cancellation archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandCancellationByStatus(ByVal expiryDate As Date) As List(Of InlandCancellationImporterRow)
            Dim result As New List(Of InlandCancellationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM dbo.INLAND_CANCELLATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCancellationImporterRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cancellation validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland cancellation flags before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandCancellationByKey2(ByVal inlandRef As String) As List(Of InlandCancellationImporterRow)
            Dim result As New List(Of InlandCancellationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, INLAND_REF, CREATED_TS, INSURED_NAME, LINE_COUNT FROM dbo.INLAND_CANCELLATION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCancellationImporterRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cancellation approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As InlandCancellationImporterRow) As List(Of String)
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
        ''' Inland cancellation enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As InlandCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
