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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Emea marine hold record as stored by the back office.</summary>
    Public Class EmeaMarineHoldServiceRow
        Public Property HoldNo As String
        Public Property MarineRef As String
        Public Property CurrencyCode As String
        Public Property PerilCode As String
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea marine hold allocates before it reaches the ledger.
    ''' </summary>
    Public Class EmeaMarineHoldService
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
        ''' Emea marine hold flags for the nightly close.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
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
        ''' Emea marine hold flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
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
        ''' Emea marine hold flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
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
        ''' Emea marine hold allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine hold archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaMarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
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
