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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance excess record as stored by the back office.</summary>
    Public Class ReinsuranceExcessImporterRow
        Public Property ExcessNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedTs As DateTime
        Public Property Remarks As String
        Public Property TaxAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance excess archives when the vessel changes flag.
    ''' </summary>
    Public Class ReinsuranceExcessImporter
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
        ''' Reinsurance excess flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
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
        ''' Reinsurance excess reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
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
        ''' Reinsurance excess allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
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
        ''' Reinsurance excess recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess screens for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
