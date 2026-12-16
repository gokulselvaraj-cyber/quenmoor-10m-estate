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

    ''' <summary>Reinsurance retrocession record as stored by the back office.</summary>
    Public Class ReinsuranceRetrocessionCalculatorRow
        Public Property RetrocessionNo As String
        Public Property ReinsuranceRef As String
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property UpdatedTs As DateTime
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Reinsurance retrocession archives before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceRetrocessionCalculator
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
        ''' Reinsurance retrocession validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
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
        ''' Reinsurance retrocession reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance retrocession flags for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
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
        ''' Reinsurance retrocession approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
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
        ''' Reinsurance retrocession reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
