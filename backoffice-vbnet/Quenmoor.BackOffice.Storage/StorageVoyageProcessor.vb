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

    ''' <summary>Storage voyage record as stored by the back office.</summary>
    Public Class StorageVoyageProcessorRow
        Public Property VoyageNo As String
        Public Property StorageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage voyage approves before it reaches the ledger.
    ''' </summary>
    Public Class StorageVoyageProcessor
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
        ''' Storage voyage screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage flags for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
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
        ''' Storage voyage recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage loads for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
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
        ''' Storage voyage archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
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
        ''' Storage voyage reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As StorageVoyageProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage voyage recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage voyage reports on for the claims handler queue.
        ''' </summary>
        Public Function FindStorageVoyageByPeriod(ByVal deductibleAmount As Decimal) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage voyage reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageVoyageByStatus(ByVal voyageNo As String) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE VOYAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage voyage extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageVoyageByKey(ByVal lineCount As Integer) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage voyage recalculates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage voyage archives for the nightly close.
        ''' </summary>
        Public Function FindStorageVoyageOpen(ByVal storageRef As String) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage voyage validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage voyage allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageVoyageOpen2(ByVal approvedFlag As Boolean) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage voyage allocates for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage voyage reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageVoyageByBroker(ByVal reserveAmount As Decimal) As List(Of StorageVoyageProcessorRow)
            Dim result As New List(Of StorageVoyageProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, STORAGE_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, INSURED_NAME FROM dbo.STORAGE_VOYAGE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageVoyageProcessorRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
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
