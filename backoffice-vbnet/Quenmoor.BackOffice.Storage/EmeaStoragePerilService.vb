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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage peril record as stored by the back office.</summary>
    Public Class EmeaStoragePerilServiceRow
        Public Property PerilNo As String
        Public Property StorageRef As String
        Public Property SumInsured As Decimal
        Public Property CreatedTs As DateTime
        Public Property VesselName As String
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date
        Public Property CancelledFlag As Boolean
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea storage peril recalculates after the broker amends the slip.
    ''' </summary>
    Public Class EmeaStoragePerilService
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
        ''' Emea storage peril approves for the nightly close.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril reports on for sanction screening.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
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
        ''' Emea storage peril approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage peril reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaStoragePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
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
