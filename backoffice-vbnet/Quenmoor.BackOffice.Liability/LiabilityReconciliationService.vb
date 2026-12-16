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
    Public Class LiabilityReconciliationServiceRow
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
    ''' Liability reconciliation approves so finance can reconcile.
    ''' </summary>
    Public Class LiabilityReconciliationService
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
        ''' Liability reconciliation flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation enriches for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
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
        ''' Liability reconciliation enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation allocates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityReconciliationOpen(ByVal createdBy As String) As List(Of LiabilityReconciliationServiceRow)
            Dim result As New List(Of LiabilityReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM dbo.LIABILITY_RECONCILIATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReconciliationServiceRow()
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

        ''' <summary>
        ''' Liability reconciliation reports on so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityReconciliationOpen2(ByVal reconciliationNo As String) As List(Of LiabilityReconciliationServiceRow)
            Dim result As New List(Of LiabilityReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM dbo.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReconciliationServiceRow()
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

        ''' <summary>
        ''' Liability reconciliation recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As LiabilityReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reconciliation recalculates for sanction screening.
        ''' </summary>
        Public Function FindLiabilityReconciliationByKey(ByVal createdBy As String) As List(Of LiabilityReconciliationServiceRow)
            Dim result As New List(Of LiabilityReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM dbo.LIABILITY_RECONCILIATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReconciliationServiceRow()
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
