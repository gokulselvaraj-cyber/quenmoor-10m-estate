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

    ''' <summary>Offshore currency record as stored by the back office.</summary>
    Public Class OffshoreCurrencyRepositoryRow
        Public Property CurrencyNo As String
        Public Property OffshoreRef As String
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property BrokerRef As String
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore currency reconciles so finance can reconcile.
    ''' </summary>
    Public Class OffshoreCurrencyRepository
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
        ''' Offshore currency flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency archives for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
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
        ''' Offshore currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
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
        ''' Offshore currency allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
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
