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

    ''' <summary>Storage surveyor record as stored by the back office.</summary>
    Public Class StorageSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property StorageRef As String
        Public Property NetAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Storage surveyor reverses for sanction screening.
    ''' </summary>
    Public Class StorageSurveyorService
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
        ''' Storage surveyor enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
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
        ''' Storage surveyor re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor extracts for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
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
        ''' Storage surveyor archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor flags for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor screens for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor loads for sanction screening.
        ''' </summary>
        Public Function FindStorageSurveyorByKey(ByVal storageRef As String) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor loads before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage surveyor flags for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage surveyor flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageSurveyorByBroker(ByVal taxAmount As Decimal) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor loads for sanction screening.
        ''' </summary>
        Public Function FindStorageSurveyorByStatus(ByVal surveyorNo As String) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor loads when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage surveyor approves for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor screens for the claims handler queue.
        ''' </summary>
        Public Function FindStorageSurveyorByPeriod(ByVal taxAmount As Decimal) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage surveyor re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageSurveyorByPeriod2(ByVal reserveAmount As Decimal) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage surveyor loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageSurveyorOpen(ByVal countryCode As String) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage surveyor reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageSurveyorByBroker2(ByVal containerCount As Integer) As List(Of StorageSurveyorServiceRow)
            Dim result As New List(Of StorageSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, STORAGE_REF, NET_AMOUNT, APPROVED_FLAG, RESERVE_AMOUNT FROM dbo.STORAGE_SURVEYOR WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
