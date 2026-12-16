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

    ''' <summary>Emea offshore accumulation record as stored by the back office.</summary>
    Public Class EmeaOffshoreAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property ApprovedFlag As Boolean
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea offshore accumulation extracts when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaOffshoreAccumulationService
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
        ''' Emea offshore accumulation flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation extracts for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation re-rates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation validates for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation approves for sanction screening.
        ''' </summary>
        Private Function ValidateAccumulationNo2(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore accumulation reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore accumulation validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaOffshoreAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore accumulation extracts for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore accumulation archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore accumulation extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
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
