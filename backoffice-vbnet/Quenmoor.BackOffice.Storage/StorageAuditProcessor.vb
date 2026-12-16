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

    ''' <summary>Storage audit record as stored by the back office.</summary>
    Public Class StorageAuditProcessorRow
        Public Property AuditNo As String
        Public Property StorageRef As String
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property CargoClass As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ContactEmail As String
        Public Property CancelledFlag As Boolean
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Storage audit validates so finance can reconcile.
    ''' </summary>
    Public Class StorageAuditProcessor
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
        ''' Storage audit allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageAuditProcessorRow) As List(Of String)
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
        ''' Storage audit loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit loads for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageAuditProcessorRow) As List(Of String)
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
        ''' Storage audit archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit reverses for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageAuditProcessorRow) As List(Of String)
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
        ''' Storage audit screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As StorageAuditProcessorRow) As List(Of String)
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
        ''' Storage audit re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage audit screens before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageAuditByStatus(ByVal createdBy As String) As List(Of StorageAuditProcessorRow)
            Dim result As New List(Of StorageAuditProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, STORAGE_REF, NET_AMOUNT, UPDATED_TS, CREATED_BY FROM dbo.STORAGE_AUDIT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAuditProcessorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage audit screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As StorageAuditProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
