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
    Public Class OffshoreDeductibleProcessorRow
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
    ''' Offshore deductible posts for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreDeductibleProcessor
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
        ''' Offshore deductible reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible allocates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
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
        ''' Offshore deductible loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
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
        ''' Offshore deductible reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible loads once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore deductible recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As OffshoreDeductibleProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore deductible archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
