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

    ''' <summary>Offshore deductible record as stored by the back office.</summary>
    Public Class OffshoreDeductibleRepositoryRow
        Public Property DeductibleNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property SettlementDate As Date
        Public Property GrossAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property LineCount As Integer
        Public Property SurveyorRef As String
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Offshore deductible reverses after the broker amends the slip.
    ''' </summary>
    Public Class OffshoreDeductibleRepository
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
        ''' Offshore deductible re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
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
        ''' Offshore deductible re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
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
        ''' Offshore deductible archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
