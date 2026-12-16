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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance depot record as stored by the back office.</summary>
    Public Class ReinsuranceDepotRepositoryRow
        Public Property DepotNo As String
        Public Property ReinsuranceRef As String
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property NetAmount As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property CancelledFlag As Boolean
        Public Property Quantity As Integer
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Reinsurance depot flags for the quarter-end accrual.
    ''' </summary>
    Public Class ReinsuranceDepotRepository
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
        ''' Reinsurance depot extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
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
        ''' Reinsurance depot validates for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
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
        ''' Reinsurance depot reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceDepotRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
