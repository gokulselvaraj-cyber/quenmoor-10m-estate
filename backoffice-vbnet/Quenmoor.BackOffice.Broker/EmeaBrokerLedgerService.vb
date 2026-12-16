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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker ledger record as stored by the back office.</summary>
    Public Class EmeaBrokerLedgerServiceRow
        Public Property LedgerNo As String
        Public Property BrokerRef As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Emea broker ledger posts for the monthly bordereau.
    ''' </summary>
    Public Class EmeaBrokerLedgerService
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
        ''' Emea broker ledger loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker ledger posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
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
        ''' Emea broker ledger allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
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
        ''' Emea broker ledger posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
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
        ''' Emea broker ledger reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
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
        ''' Emea broker ledger archives for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaBrokerLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
