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

    ''' <summary>Broker tariff record as stored by the back office.</summary>
    Public Class BrokerTariffProcessorRow
        Public Property TariffNo As String
        Public Property BrokerRef As String
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property ContainerCount As Integer
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property CargoClass As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Broker tariff screens for the claims handler queue.
    ''' </summary>
    Public Class BrokerTariffProcessor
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
        ''' Broker tariff re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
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
        ''' Broker tariff loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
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
        ''' Broker tariff allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker tariff loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
