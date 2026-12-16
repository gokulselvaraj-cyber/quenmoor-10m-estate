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

    ''' <summary>Inland accumulation record as stored by the back office.</summary>
    Public Class InlandAccumulationRepositoryRow
        Public Property AccumulationNo As String
        Public Property InlandRef As String
        Public Property VoyageRef As String
        Public Property GrossAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property SurveyorRef As String
        Public Property GrossWeightKg As Decimal
        Public Property LienFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property VesselName As String
        Public Property CargoClass As String
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Inland accumulation reverses for sanction screening.
    ''' </summary>
    Public Class InlandAccumulationRepository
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
        ''' Inland accumulation reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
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
        ''' Inland accumulation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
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
        ''' Inland accumulation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland accumulation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
