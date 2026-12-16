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

    ''' <summary>Offshore retrocession record as stored by the back office.</summary>
    Public Class OffshoreRetrocessionRepositoryRow
        Public Property RetrocessionNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property SettlementDate As Date
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Offshore retrocession reverses before it reaches the ledger.
    ''' </summary>
    Public Class OffshoreRetrocessionRepository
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
        ''' Offshore retrocession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession enriches for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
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
        ''' Offshore retrocession loads for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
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
        ''' Offshore retrocession loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore retrocession re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
