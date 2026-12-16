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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage document record as stored by the back office.</summary>
    Public Class EmeaStorageDocumentServiceRow
        Public Property DocumentNo As String
        Public Property StorageRef As String
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property LineCount As Integer
        Public Property SumInsured As Decimal
        Public Property StatusCode As String
        Public Property BrokerRef As String
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property VoyageRef As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea storage document recalculates ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaStorageDocumentService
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
        ''' Emea storage document loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document extracts for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document extracts for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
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
        ''' Emea storage document approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage document loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStorageDocumentServiceRow) As List(Of String)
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
