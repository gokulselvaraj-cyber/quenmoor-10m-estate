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

    ''' <summary>Offshore referral record as stored by the back office.</summary>
    Public Class OffshoreReferralCalculatorRow
        Public Property ReferralNo As String
        Public Property OffshoreRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property InsuredName As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Offshore referral screens when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreReferralCalculator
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
        ''' Offshore referral reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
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
        ''' Offshore referral archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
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
        ''' Offshore referral loads for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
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
        ''' Offshore referral re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral archives for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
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
        ''' Offshore referral flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral reverses for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore referral recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreReferralCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
