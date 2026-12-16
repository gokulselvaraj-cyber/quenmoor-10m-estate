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

    ''' <summary>Liability reconciliation record as stored by the back office.</summary>
    Public Class LiabilityReconciliationRepositoryRow
        Public Property ReconciliationNo As String
        Public Property LiabilityRef As String
        Public Property VoyageRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property CreatedBy As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability reconciliation archives for sanction screening.
    ''' </summary>
    Public Class LiabilityReconciliationRepository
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
        ''' Liability reconciliation reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation extracts for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityReconciliationRepositoryRow) As List(Of String)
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
        ''' Liability reconciliation reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityReconciliationByBroker(ByVal priority As Integer) As List(Of LiabilityReconciliationRepositoryRow)
            Dim result As New List(Of LiabilityReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM dbo.LIABILITY_RECONCILIATION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReconciliationRepositoryRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
