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

    ''' <summary>Offshore recovery record as stored by the back office.</summary>
    Public Class OffshoreRecoveryProcessorRow
        Public Property RecoveryNo As String
        Public Property OffshoreRef As String
        Public Property SettlementDate As Date
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property PerilCode As String
        Public Property CurrencyCode As String
        Public Property CreatedBy As String
        Public Property CargoClass As String
        Public Property CreatedTs As DateTime
        Public Property Quantity As Integer
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Offshore recovery extracts for the claims handler queue.
    ''' </summary>
    Public Class OffshoreRecoveryProcessor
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
        ''' Offshore recovery re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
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
        ''' Offshore recovery extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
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
        ''' Offshore recovery posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore recovery re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreRecoveryProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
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
