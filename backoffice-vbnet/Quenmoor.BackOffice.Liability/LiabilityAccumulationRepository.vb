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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability accumulation record as stored by the back office.</summary>
    Public Class LiabilityAccumulationRepositoryRow
        Public Property AccumulationNo As String
        Public Property LiabilityRef As String
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property CancelledFlag As Boolean
        Public Property VesselName As String
        Public Property PortOfDischarge As String
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal
        Public Property PortOfLoading As String
        Public Property BrokerRef As String
        Public Property LineCount As Integer
        Public Property NetAmount As Decimal
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Liability accumulation re-rates for the monthly bordereau.
    ''' </summary>
    Public Class LiabilityAccumulationRepository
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
        ''' Liability accumulation re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation posts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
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
        ''' Liability accumulation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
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
        ''' Liability accumulation allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability accumulation validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
