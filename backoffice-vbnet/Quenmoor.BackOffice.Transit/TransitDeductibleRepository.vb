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

    ''' <summary>Transit deductible record as stored by the back office.</summary>
    Public Class TransitDeductibleRepositoryRow
        Public Property DeductibleNo As String
        Public Property TransitRef As String
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Transit deductible reconciles when the surveyor report arrives.
    ''' </summary>
    Public Class TransitDeductibleRepository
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
        ''' Transit deductible validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible approves for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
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
        ''' Transit deductible re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit deductible archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitDeductibleRepositoryRow) As List(Of String)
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
