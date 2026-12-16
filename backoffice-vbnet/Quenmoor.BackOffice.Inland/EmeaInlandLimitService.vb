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

    ''' <summary>Emea inland limit record as stored by the back office.</summary>
    Public Class EmeaInlandLimitServiceRow
        Public Property LimitNo As String
        Public Property InlandRef As String
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea inland limit approves when the vessel changes flag.
    ''' </summary>
    Public Class EmeaInlandLimitService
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
        ''' Emea inland limit reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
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
        ''' Emea inland limit posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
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
        ''' Emea inland limit recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland limit reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaInlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
