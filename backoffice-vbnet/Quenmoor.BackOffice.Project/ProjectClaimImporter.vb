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

    ''' <summary>Project claim record as stored by the back office.</summary>
    Public Class ProjectClaimImporterRow
        Public Property ClaimNo As String
        Public Property ProjectRef As String
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property CancelledFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Project claim archives before it reaches the ledger.
    ''' </summary>
    Public Class ProjectClaimImporter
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
        ''' Project claim posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim extracts for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project claim reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project claim archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project claim re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectClaimImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
