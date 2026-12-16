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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit inspection record as stored by the back office.</summary>
    Public Class TransitInspectionServiceRow
        Public Property InspectionNo As String
        Public Property TransitRef As String
        Public Property BrokerRef As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Transit inspection enriches after the broker amends the slip.
    ''' </summary>
    Public Class TransitInspectionService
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
        ''' Transit inspection loads for the nightly close.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitInspectionServiceRow) As List(Of String)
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
        ''' Transit inspection extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection reports on for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit inspection archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As TransitInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
