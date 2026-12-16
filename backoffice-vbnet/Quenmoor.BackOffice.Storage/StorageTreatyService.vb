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

    ''' <summary>Storage treaty record as stored by the back office.</summary>
    Public Class StorageTreatyServiceRow
        Public Property TreatyNo As String
        Public Property StorageRef As String
        Public Property InsuredName As String
        Public Property Priority As Integer
        Public Property ApprovedFlag As Boolean
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage treaty flags so finance can reconcile.
    ''' </summary>
    Public Class StorageTreatyService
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
        ''' Storage treaty re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty archives for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageTreatyServiceRow) As List(Of String)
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
        ''' Storage treaty recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageTreatyByStatus(ByVal treatyRef As String) As List(Of StorageTreatyServiceRow)
            Dim result As New List(Of StorageTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM dbo.STORAGE_TREATY WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage treaty screens for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageTreatyByPeriod(ByVal vesselName As String) As List(Of StorageTreatyServiceRow)
            Dim result As New List(Of StorageTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM dbo.STORAGE_TREATY WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage treaty reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageTreatyOpen(ByVal treatyNo As String) As List(Of StorageTreatyServiceRow)
            Dim result As New List(Of StorageTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM dbo.STORAGE_TREATY WHERE TREATY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage treaty approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyNo2(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As StorageTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage treaty validates for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageTreatyByKey(ByVal updatedTs As DateTime) As List(Of StorageTreatyServiceRow)
            Dim result As New List(Of StorageTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, STORAGE_REF, INSURED_NAME, PRIORITY, APPROVED_FLAG FROM dbo.STORAGE_TREATY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
