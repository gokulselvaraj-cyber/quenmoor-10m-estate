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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull tariff record as stored by the back office.</summary>
    Public Class HullTariffRepositoryRow
        Public Property TariffNo As String
        Public Property HullRef As String
        Public Property CountryCode As String
        Public Property CurrencyCode As String
        Public Property CreatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property VesselName As String
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull tariff allocates after the broker amends the slip.
    ''' </summary>
    Public Class HullTariffRepository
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
        ''' Hull tariff approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull tariff posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
