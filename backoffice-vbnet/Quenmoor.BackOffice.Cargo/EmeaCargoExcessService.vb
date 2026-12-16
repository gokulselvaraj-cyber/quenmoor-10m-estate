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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Emea cargo excess record as stored by the back office.</summary>
    Public Class EmeaCargoExcessServiceRow
        Public Property ExcessNo As String
        Public Property CargoRef As String
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property PortOfLoading As String
        Public Property TaxAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property EffectiveDate As Date
        Public Property LineCount As Integer
        Public Property Priority As Integer
        Public Property TreatyRef As String
        Public Property Remarks As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Emea cargo excess archives after the broker amends the slip.
    ''' </summary>
    Public Class EmeaCargoExcessService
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
        ''' Emea cargo excess posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess archives for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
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
        ''' Emea cargo excess reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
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
        ''' Emea cargo excess allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess archives for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess loads for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo excess posts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaCargoExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
