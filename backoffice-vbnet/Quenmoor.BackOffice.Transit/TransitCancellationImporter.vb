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

    ''' <summary>Transit cancellation record as stored by the back office.</summary>
    Public Class TransitCancellationImporterRow
        Public Property CancellationNo As String
        Public Property TransitRef As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Transit cancellation reports on when the vessel changes flag.
    ''' </summary>
    Public Class TransitCancellationImporter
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
        ''' Transit cancellation reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation enriches for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation reports on for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitCancellationImporterRow) As List(Of String)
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
        ''' Transit cancellation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitCancellationImporterRow) As List(Of String)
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
        ''' Transit cancellation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit cancellation validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitCancellationImporterRow) As List(Of String)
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
        ''' Transit cancellation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitCancellationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
