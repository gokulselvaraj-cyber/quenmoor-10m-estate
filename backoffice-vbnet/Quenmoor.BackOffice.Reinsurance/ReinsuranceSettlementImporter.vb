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

    ''' <summary>Reinsurance settlement record as stored by the back office.</summary>
    Public Class ReinsuranceSettlementImporterRow
        Public Property SettlementNo As String
        Public Property ReinsuranceRef As String
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property VesselName As String
        Public Property GrossWeightKg As Decimal
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance settlement validates before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceSettlementImporter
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
        ''' Reinsurance settlement loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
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
        ''' Reinsurance settlement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement reverses for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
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
        ''' Reinsurance settlement reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As ReinsuranceSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance settlement reports on for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
