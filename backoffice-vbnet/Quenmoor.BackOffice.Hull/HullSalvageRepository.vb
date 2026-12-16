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

    ''' <summary>Hull salvage record as stored by the back office.</summary>
    Public Class HullSalvageRepositoryRow
        Public Property SalvageNo As String
        Public Property HullRef As String
        Public Property ReserveAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Hull salvage archives for the monthly bordereau.
    ''' </summary>
    Public Class HullSalvageRepository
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
        ''' Hull salvage archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage validates for sanction screening.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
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
        ''' Hull salvage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull salvage re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullSalvageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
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
