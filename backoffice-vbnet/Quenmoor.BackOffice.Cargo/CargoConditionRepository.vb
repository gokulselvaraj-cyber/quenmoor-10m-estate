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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo condition record as stored by the back office.</summary>
    Public Class CargoConditionRepositoryRow
        Public Property ConditionNo As String
        Public Property CargoRef As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property VesselName As String
        Public Property LienFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Cargo condition allocates once the treaty year rolls over.
    ''' </summary>
    Public Class CargoConditionRepository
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
        ''' Cargo condition loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition approves for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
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
        ''' Cargo condition reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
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
        ''' Cargo condition archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo condition archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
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
        ''' Cargo condition reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoConditionRepositoryRow) As List(Of String)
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
