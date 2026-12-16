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

    ''' <summary>Liability shipment record as stored by the back office.</summary>
    Public Class LiabilityShipmentServiceRow
        Public Property ShipmentNo As String
        Public Property LiabilityRef As String
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property VoyageRef As String
        Public Property VesselName As String
        Public Property PortOfLoading As String
        Public Property CargoClass As String
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability shipment allocates for the quarter-end accrual.
    ''' </summary>
    Public Class LiabilityShipmentService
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
        ''' Liability shipment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment reports on for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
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
        ''' Liability shipment enriches for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment approves for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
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
        ''' Liability shipment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability shipment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityShipmentServiceRow) As List(Of String)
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
