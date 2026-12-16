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

    ''' <summary>Cargo reserve record as stored by the back office.</summary>
    Public Class CargoReserveImporterRow
        Public Property ReserveNo As String
        Public Property CargoRef As String
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property BrokerRef As String
        Public Property RatePct As Decimal
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Cargo reserve loads for sanction screening.
    ''' </summary>
    Public Class CargoReserveImporter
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
        ''' Cargo reserve reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve posts for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoReserveImporterRow) As List(Of String)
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
        ''' Cargo reserve archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve validates for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoReserveImporterRow) As List(Of String)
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
        ''' Cargo reserve archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo reserve flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
