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

    ''' <summary>Offshore ledger record as stored by the back office.</summary>
    Public Class OffshoreLedgerRepositoryRow
        Public Property LedgerNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property CargoClass As String
        Public Property ContainerCount As Integer
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Offshore ledger approves for the quarter-end accrual.
    ''' </summary>
    Public Class OffshoreLedgerRepository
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
        ''' Offshore ledger extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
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
        ''' Offshore ledger approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger enriches for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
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
        ''' Offshore ledger reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger approves for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore ledger validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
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
        ''' Offshore ledger allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreLedgerRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
