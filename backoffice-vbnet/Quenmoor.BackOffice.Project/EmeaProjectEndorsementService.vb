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

    ''' <summary>Emea project endorsement record as stored by the back office.</summary>
    Public Class EmeaProjectEndorsementServiceRow
        Public Property EndorsementNo As String
        Public Property ProjectRef As String
        Public Property Priority As Integer
        Public Property Remarks As String
        Public Property VesselName As String
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property SumInsured As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea project endorsement validates before it reaches the ledger.
    ''' </summary>
    Public Class EmeaProjectEndorsementService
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
        ''' Emea project endorsement archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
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
        ''' Emea project endorsement flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement reverses for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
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
        ''' Emea project endorsement recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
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
        ''' Emea project endorsement reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project endorsement recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
