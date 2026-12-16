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

    ''' <summary>Storage reconciliation record as stored by the back office.</summary>
    Public Class StorageReconciliationServiceRow
        Public Property ReconciliationNo As String
        Public Property StorageRef As String
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Storage reconciliation reverses for the quarter-end accrual.
    ''' </summary>
    Public Class StorageReconciliationService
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
        ''' Storage reconciliation archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation screens for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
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
        ''' Storage reconciliation archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageReconciliationByKey(ByVal storageRef As String) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageReconciliationByBroker(ByVal createdBy As String) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reconciliation screens for the nightly close.
        ''' </summary>
        Private Function ValidateReconciliationNo2(ByVal rec As StorageReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindStorageReconciliationByBroker2(ByVal approvedFlag As Boolean) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageReconciliationByKey2(ByVal grossAmount As Decimal) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageReconciliationByPeriod(ByVal createdBy As String) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageReconciliationByKey3(ByVal countryCode As String) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageReconciliationByBroker3(ByVal countryCode As String) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reconciliation reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindStorageReconciliationByStatus(ByVal approvedFlag As Boolean) As List(Of StorageReconciliationServiceRow)
            Dim result As New List(Of StorageReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
