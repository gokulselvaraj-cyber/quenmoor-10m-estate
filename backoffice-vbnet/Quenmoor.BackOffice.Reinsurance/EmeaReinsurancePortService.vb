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

    ''' <summary>Emea reinsurance port record as stored by the back office.</summary>
    Public Class EmeaReinsurancePortServiceRow
        Public Property PortNo As String
        Public Property ReinsuranceRef As String
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property Quantity As Integer
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea reinsurance port allocates after the broker amends the slip.
    ''' </summary>
    Public Class EmeaReinsurancePortService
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
        ''' Emea reinsurance port enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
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
        ''' Emea reinsurance port re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance port recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaReinsurancePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
