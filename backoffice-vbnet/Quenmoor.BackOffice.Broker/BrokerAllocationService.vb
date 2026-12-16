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

    ''' <summary>Broker allocation record as stored by the back office.</summary>
    Public Class BrokerAllocationServiceRow
        Public Property AllocationNo As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property ContactEmail As String
        Public Property CargoClass As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Broker allocation validates ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerAllocationService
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
        ''' Broker allocation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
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
        ''' Broker allocation validates for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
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
        ''' Broker allocation archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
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
        ''' Broker allocation loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker allocation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
