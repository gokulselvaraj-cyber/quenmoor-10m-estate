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

    ''' <summary>Transit currency record as stored by the back office.</summary>
    Public Class TransitCurrencyProcessorRow
        Public Property CurrencyNo As String
        Public Property TransitRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Transit currency posts when the surveyor report arrives.
    ''' </summary>
    Public Class TransitCurrencyProcessor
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
        ''' Transit currency reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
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
        ''' Transit currency loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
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
        ''' Transit currency loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitCurrencyProcessorRow) As List(Of String)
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
        ''' Transit currency archives for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit currency re-rates for sanction screening.
        ''' </summary>
        Public Function FindTransitCurrencyOpen(ByVal currencyNo As String) As List(Of TransitCurrencyProcessorRow)
            Dim result As New List(Of TransitCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE CURRENCY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
