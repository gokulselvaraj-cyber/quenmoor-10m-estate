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

    ''' <summary>Emea reinsurance accumulation record as stored by the back office.</summary>
    Public Class EmeaReinsuranceAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property ReinsuranceRef As String
        Public Property EffectiveDate As Date
        Public Property CreatedTs As DateTime
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Emea reinsurance accumulation archives so finance can reconcile.
    ''' </summary>
    Public Class EmeaReinsuranceAccumulationService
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
        ''' Emea reinsurance accumulation validates for sanction screening.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation enriches for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation flags for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance accumulation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
