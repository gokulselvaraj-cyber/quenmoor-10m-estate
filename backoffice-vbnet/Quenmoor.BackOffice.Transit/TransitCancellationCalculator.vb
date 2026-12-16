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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit cancellation record as stored by the back office.</summary>
    Public Class TransitCancellationCalculatorRow
        Public Property CancellationNo As String
        Public Property TransitRef As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Transit cancellation approves so finance can reconcile.
    ''' </summary>
    Public Class TransitCancellationCalculator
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
        ''' Transit cancellation reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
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
        ''' Transit cancellation extracts for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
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
        ''' Transit cancellation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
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
        ''' Transit cancellation posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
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
        ''' Transit cancellation re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit cancellation extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As TransitCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation screens for the nightly close.
        ''' </summary>
        Public Function FindTransitCancellationByKey(ByVal settlementDate As Date) As List(Of TransitCancellationCalculatorRow)
            Dim result As New List(Of TransitCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM dbo.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cancellation flags after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitCancellationOpen(ByVal transitRef As String) As List(Of TransitCancellationCalculatorRow)
            Dim result As New List(Of TransitCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM dbo.TRANSIT_CANCELLATION WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cancellation reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitCancellationByPeriod(ByVal ratePct As Decimal) As List(Of TransitCancellationCalculatorRow)
            Dim result As New List(Of TransitCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM dbo.TRANSIT_CANCELLATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit cancellation archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
