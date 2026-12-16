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

    ''' <summary>Storage slip record as stored by the back office.</summary>
    Public Class StorageSlipImporterRow
        Public Property SlipNo As String
        Public Property StorageRef As String
        Public Property ReserveAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property CreatedBy As String
        Public Property GrossAmount As Decimal
        Public Property SettlementDate As Date
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Storage slip recalculates for the claims handler queue.
    ''' </summary>
    Public Class StorageSlipImporter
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
        ''' Storage slip archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageSlipImporterRow) As List(Of String)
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
        ''' Storage slip re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageSlipImporterRow) As List(Of String)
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
        ''' Storage slip approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSlipNo2(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageSlipByPeriod(ByVal slipNo As String) As List(Of StorageSlipImporterRow)
            Dim result As New List(Of StorageSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage slip enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As StorageSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage slip extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageSlipOpen(ByVal reserveAmount As Decimal) As List(Of StorageSlipImporterRow)
            Dim result As New List(Of StorageSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_SLIP WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage slip reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage slip flags so finance can reconcile.
        ''' </summary>
        Public Function FindStorageSlipByBroker(ByVal slipNo As String) As List(Of StorageSlipImporterRow)
            Dim result As New List(Of StorageSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
