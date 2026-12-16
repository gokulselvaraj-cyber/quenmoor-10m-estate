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

    ''' <summary>Inland limit record as stored by the back office.</summary>
    Public Class InlandLimitCalculatorRow
        Public Property LimitNo As String
        Public Property InlandRef As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland limit recalculates when the vessel changes flag.
    ''' </summary>
    Public Class InlandLimitCalculator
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
        ''' Inland limit recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit archives for the nightly close.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit flags for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit flags for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit screens for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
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
        ''' Inland limit re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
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
        ''' Inland limit extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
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
