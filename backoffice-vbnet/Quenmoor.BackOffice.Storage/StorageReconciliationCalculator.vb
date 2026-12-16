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

    ''' <summary>Storage reconciliation record as stored by the back office.</summary>
    Public Class StorageReconciliationCalculatorRow
        Public Property ReconciliationNo As String
        Public Property StorageRef As String
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Storage reconciliation allocates ahead of the audit cut-off.
    ''' </summary>
    Public Class StorageReconciliationCalculator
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
        ''' Storage reconciliation archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation screens for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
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
        ''' Storage reconciliation reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation reports on for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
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
        ''' Storage reconciliation approves for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
