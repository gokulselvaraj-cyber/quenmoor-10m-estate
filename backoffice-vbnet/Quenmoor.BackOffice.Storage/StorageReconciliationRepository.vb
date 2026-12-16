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
    Public Class StorageReconciliationRepositoryRow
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
    ''' Storage reconciliation loads for the quarter-end accrual.
    ''' </summary>
    Public Class StorageReconciliationRepository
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
        ''' Storage reconciliation validates for the nightly close.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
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
        ''' Storage reconciliation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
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
        ''' Storage reconciliation reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation re-rates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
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
        ''' Storage reconciliation reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reconciliation loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reconciliation reports on for the nightly close.
        ''' </summary>
        Public Function FindStorageReconciliationOpen(ByVal grossWeightKg As Decimal) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
        ''' Storage reconciliation reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageReconciliationOpen2(ByVal grossWeightKg As Decimal) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
        ''' Storage reconciliation reverses for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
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
        ''' Storage reconciliation reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageReconciliationOpen3(ByVal grossAmount As Decimal) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
        ''' Storage reconciliation approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageReconciliationByKey(ByVal priority As Integer) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
        ''' Storage reconciliation approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReconciliationNo2(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As StorageReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reconciliation re-rates for sanction screening.
        ''' </summary>
        Public Function FindStorageReconciliationOpen4(ByVal countryCode As String) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
        ''' Storage reconciliation reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageReconciliationOpen5(ByVal createdBy As String) As List(Of StorageReconciliationRepositoryRow)
            Dim result As New List(Of StorageReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM dbo.STORAGE_RECONCILIATION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReconciliationRepositoryRow()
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
