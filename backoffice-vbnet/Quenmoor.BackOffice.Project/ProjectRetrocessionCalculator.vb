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

    ''' <summary>Project retrocession record as stored by the back office.</summary>
    Public Class ProjectRetrocessionCalculatorRow
        Public Property RetrocessionNo As String
        Public Property ProjectRef As String
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property CancelledFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property PortOfLoading As String
        Public Property VesselName As String
        Public Property ReserveAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property Priority As Integer
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Project retrocession reconciles for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectRetrocessionCalculator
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
        ''' Project retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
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
        ''' Project retrocession reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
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
        ''' Project retrocession recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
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
        ''' Project retrocession archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project retrocession screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
