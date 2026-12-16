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

    ''' <summary>Storage cession record as stored by the back office.</summary>
    Public Class StorageCessionRepositoryRow
        Public Property CessionNo As String
        Public Property StorageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Storage cession reconciles before it reaches the ledger.
    ''' </summary>
    Public Class StorageCessionRepository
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
        ''' Storage cession validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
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
        ''' Storage cession reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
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
        ''' Storage cession screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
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
        ''' Storage cession approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession archives so finance can reconcile.
        ''' </summary>
        Public Function FindStorageCessionByKey(ByVal statusCode As String) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageCessionByStatus(ByVal netAmount As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageCessionByPeriod(ByVal netAmount As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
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
        ''' Storage cession reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageCessionByKey2(ByVal cessionNo As String) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage cession recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageCessionByPeriod2(ByVal reserveAmount As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession recalculates for sanction screening.
        ''' </summary>
        Public Function FindStorageCessionByKey3(ByVal reserveAmount As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession validates for sanction screening.
        ''' </summary>
        Public Function FindStorageCessionByKey4(ByVal grossWeightKg As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As StorageCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage cession allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage cession archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageCessionByBroker(ByVal grossWeightKg As Decimal) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage cession re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageCessionByKey5(ByVal createdTs As DateTime) As List(Of StorageCessionRepositoryRow)
            Dim result As New List(Of StorageCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM dbo.STORAGE_CESSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
