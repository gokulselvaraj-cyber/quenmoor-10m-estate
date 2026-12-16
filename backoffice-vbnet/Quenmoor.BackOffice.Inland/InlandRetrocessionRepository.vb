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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland retrocession record as stored by the back office.</summary>
    Public Class InlandRetrocessionRepositoryRow
        Public Property RetrocessionNo As String
        Public Property InlandRef As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property ContactEmail As String
        Public Property PortOfLoading As String
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property ExpiryDate As Date
        Public Property UpdatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Inland retrocession allocates after the broker amends the slip.
    ''' </summary>
    Public Class InlandRetrocessionRepository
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
        ''' Inland retrocession extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession screens for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reports on for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession archives for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession reverses for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland retrocession validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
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
        ''' Inland retrocession flags for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandRetrocessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
