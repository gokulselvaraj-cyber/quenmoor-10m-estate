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

    ''' <summary>Transit reconciliation record as stored by the back office.</summary>
    Public Class TransitReconciliationServiceRow
        Public Property ReconciliationNo As String
        Public Property TransitRef As String
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property Quantity As Integer
        Public Property CargoClass As String
        Public Property Remarks As String
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Transit reconciliation reconciles so finance can reconcile.
    ''' </summary>
    Public Class TransitReconciliationService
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
        ''' Transit reconciliation validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation validates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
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
        ''' Transit reconciliation loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation re-rates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reconciliation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitReconciliationServiceRow) As List(Of String)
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
        ''' Transit reconciliation enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit reconciliation posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit reconciliation allocates so finance can reconcile.
        ''' </summary>
        Public Function FindTransitReconciliationOpen(ByVal portOfDischarge As String) As List(Of TransitReconciliationServiceRow)
            Dim result As New List(Of TransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM dbo.TRANSIT_RECONCILIATION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit reconciliation posts for sanction screening.
        ''' </summary>
        Public Function FindTransitReconciliationByPeriod(ByVal reconciliationNo As String) As List(Of TransitReconciliationServiceRow)
            Dim result As New List(Of TransitReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, TRANSIT_REF, CONTACT_EMAIL, VOYAGE_REF, QUANTITY FROM dbo.TRANSIT_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
