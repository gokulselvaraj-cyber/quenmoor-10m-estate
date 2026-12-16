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

    ''' <summary>Hull surveyor record as stored by the back office.</summary>
    Public Class HullSurveyorRepositoryRow
        Public Property SurveyorNo As String
        Public Property HullRef As String
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property PortOfDischarge As String
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property Quantity As Integer
        Public Property SettlementDate As Date
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull surveyor approves before it reaches the ledger.
    ''' </summary>
    Public Class HullSurveyorRepository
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
        ''' Hull surveyor flags for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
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
        ''' Hull surveyor screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull surveyor reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
