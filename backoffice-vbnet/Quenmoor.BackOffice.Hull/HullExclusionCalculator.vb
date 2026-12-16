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

    ''' <summary>Hull exclusion record as stored by the back office.</summary>
    Public Class HullExclusionCalculatorRow
        Public Property ExclusionNo As String
        Public Property HullRef As String
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property StatusCode As String
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Hull exclusion re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class HullExclusionCalculator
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
        ''' Hull exclusion validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reverses for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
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
        ''' Hull exclusion posts for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reverses for the nightly close.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As HullExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exclusion reverses for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull exclusion screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
