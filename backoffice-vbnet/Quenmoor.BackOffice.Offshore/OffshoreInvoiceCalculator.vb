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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore invoice record as stored by the back office.</summary>
    Public Class OffshoreInvoiceCalculatorRow
        Public Property InvoiceNo As String
        Public Property OffshoreRef As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property ContainerCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property CancelledFlag As Boolean
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Offshore invoice allocates for the nightly close.
    ''' </summary>
    Public Class OffshoreInvoiceCalculator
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
        ''' Offshore invoice posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice reverses for the nightly close.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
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
        ''' Offshore invoice archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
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
        ''' Offshore invoice allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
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
        ''' Offshore invoice reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore invoice allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As OffshoreInvoiceCalculatorRow) As List(Of String)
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
