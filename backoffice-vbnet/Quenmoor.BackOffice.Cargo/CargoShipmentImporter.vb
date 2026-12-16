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

    ''' <summary>Cargo shipment record as stored by the back office.</summary>
    Public Class CargoShipmentImporterRow
        Public Property ShipmentNo As String
        Public Property CargoRef As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Cargo shipment archives before it reaches the ledger.
    ''' </summary>
    Public Class CargoShipmentImporter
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
        ''' Cargo shipment recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment posts for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoShipmentImporterRow) As List(Of String)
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
        ''' Cargo shipment allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoShipmentImporterRow) As List(Of String)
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
        ''' Cargo shipment extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoShipmentImporterRow) As List(Of String)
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
        ''' Cargo shipment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo shipment screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
