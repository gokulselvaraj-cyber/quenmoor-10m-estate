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

    ''' <summary>Storage depot record as stored by the back office.</summary>
    Public Class StorageDepotRepositoryRow
        Public Property DepotNo As String
        Public Property StorageRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property VoyageRef As String
        Public Property RatePct As Decimal
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage depot loads for the nightly close.
    ''' </summary>
    Public Class StorageDepotRepository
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
        ''' Storage depot recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot approves for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage depot screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
