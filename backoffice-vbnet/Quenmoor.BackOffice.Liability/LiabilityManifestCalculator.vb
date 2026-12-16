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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability manifest record as stored by the back office.</summary>
    Public Class LiabilityManifestCalculatorRow
        Public Property ManifestNo As String
        Public Property LiabilityRef As String
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property CountryCode As String
        Public Property VesselName As String
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability manifest re-rates before it reaches the ledger.
    ''' </summary>
    Public Class LiabilityManifestCalculator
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
        ''' Liability manifest enriches for sanction screening.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest validates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest enriches for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
