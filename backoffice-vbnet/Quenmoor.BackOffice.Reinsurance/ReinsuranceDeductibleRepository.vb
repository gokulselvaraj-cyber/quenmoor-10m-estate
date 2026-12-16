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

    ''' <summary>Reinsurance deductible record as stored by the back office.</summary>
    Public Class ReinsuranceDeductibleRepositoryRow
        Public Property DeductibleNo As String
        Public Property ReinsuranceRef As String
        Public Property PerilCode As String
        Public Property ContainerCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property CountryCode As String
        Public Property NetAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String
        Public Property Quantity As Integer
        Public Property RatePct As Decimal
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance deductible approves for sanction screening.
    ''' </summary>
    Public Class ReinsuranceDeductibleRepository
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
        ''' Reinsurance deductible flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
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
        ''' Reinsurance deductible enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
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
        ''' Reinsurance deductible recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance deductible reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
