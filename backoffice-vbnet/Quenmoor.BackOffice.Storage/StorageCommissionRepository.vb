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

    ''' <summary>Storage commission record as stored by the back office.</summary>
    Public Class StorageCommissionRepositoryRow
        Public Property CommissionNo As String
        Public Property StorageRef As String
        Public Property CreatedTs As DateTime
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property VesselName As String
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Storage commission recalculates for the claims handler queue.
    ''' </summary>
    Public Class StorageCommissionRepository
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
        ''' Storage commission approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission posts for sanction screening.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission allocates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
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
        ''' Storage commission enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage commission reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageCommissionRepositoryRow) As List(Of String)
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
        ''' Storage commission reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage commission allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageCommissionByKey(ByVal quantity As Integer) As List(Of StorageCommissionRepositoryRow)
            Dim result As New List(Of StorageCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM dbo.STORAGE_COMMISSION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage commission enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageCommissionByKey2(ByVal vesselName As String) As List(Of StorageCommissionRepositoryRow)
            Dim result As New List(Of StorageCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM dbo.STORAGE_COMMISSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage commission reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindStorageCommissionByKey3(ByVal createdTs As DateTime) As List(Of StorageCommissionRepositoryRow)
            Dim result As New List(Of StorageCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, STORAGE_REF, CREATED_TS, STATUS_CODE, QUANTITY FROM dbo.STORAGE_COMMISSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
