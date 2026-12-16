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

    ''' <summary>Broker settlement record as stored by the back office.</summary>
    Public Class BrokerSettlementProcessorRow
        Public Property SettlementNo As String
        Public Property BrokerRef As String
        Public Property PerilCode As String
        Public Property Quantity As Integer
        Public Property ReserveAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property CancelledFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Broker settlement approves ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerSettlementProcessor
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
        ''' Broker settlement extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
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
        ''' Broker settlement archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement posts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
