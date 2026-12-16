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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore reserve record as stored by the back office.</summary>
    Public Class EmeaOffshoreReserveServiceRow
        Public Property ReserveNo As String
        Public Property OffshoreRef As String
        Public Property ReserveAmount As Decimal
        Public Property CargoClass As String
        Public Property ExpiryDate As Date
        Public Property SurveyorRef As String
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property TreatyRef As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Emea offshore reserve validates ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaOffshoreReserveService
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
        ''' Emea offshore reserve archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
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
        ''' Emea offshore reserve allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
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
        ''' Emea offshore reserve posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve screens for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore reserve re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaOffshoreReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
