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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo invoice record as stored by the back office.</summary>
    Public Class CargoInvoiceRepositoryRow
        Public Property InvoiceNo As String
        Public Property CargoRef As String
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property InsuredName As String
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Cargo invoice posts when the vessel changes flag.
    ''' </summary>
    Public Class CargoInvoiceRepository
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
        ''' Cargo invoice reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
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
        ''' Cargo invoice re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice enriches for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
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
        ''' Cargo invoice re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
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
        ''' Cargo invoice screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo invoice reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoInvoiceByStatus(ByVal currencyCode As String) As List(Of CargoInvoiceRepositoryRow)
            Dim result As New List(Of CargoInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice reports on for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoInvoiceByStatus2(ByVal reserveAmount As Decimal) As List(Of CargoInvoiceRepositoryRow)
            Dim result As New List(Of CargoInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice screens for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo invoice allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo invoice extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo invoice recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo invoice validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As CargoInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
