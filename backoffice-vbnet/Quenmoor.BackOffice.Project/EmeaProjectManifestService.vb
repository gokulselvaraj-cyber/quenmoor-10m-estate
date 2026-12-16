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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project manifest record as stored by the back office.</summary>
    Public Class EmeaProjectManifestServiceRow
        Public Property ManifestNo As String
        Public Property ProjectRef As String
        Public Property CancelledFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property PortOfDischarge As String
        Public Property CargoClass As String
        Public Property CreatedBy As String
        Public Property SurveyorRef As String
        Public Property LineCount As Integer
        Public Property TreatyRef As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Emea project manifest approves for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaProjectManifestService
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
        ''' Emea project manifest posts for sanction screening.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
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
        ''' Emea project manifest extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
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
        ''' Emea project manifest loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest flags for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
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
        ''' Emea project manifest approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project manifest re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaProjectManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
