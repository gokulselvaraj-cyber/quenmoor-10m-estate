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

    ''' <summary>Storage deductible record as stored by the back office.</summary>
    Public Class StorageDeductibleRepositoryRow
        Public Property DeductibleNo As String
        Public Property StorageRef As String
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property LineCount As Integer
        Public Property TreatyRef As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage deductible allocates after the broker amends the slip.
    ''' </summary>
    Public Class StorageDeductibleRepository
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
        ''' Storage deductible reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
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
        ''' Storage deductible reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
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
        ''' Storage deductible posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage deductible recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageDeductibleByKey(ByVal vesselName As String) As List(Of StorageDeductibleRepositoryRow)
            Dim result As New List(Of StorageDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_DEDUCTIBLE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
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
        ''' Storage deductible flags for the claims handler queue.
        ''' </summary>
        Public Function FindStorageDeductibleOpen(ByVal storageRef As String) As List(Of StorageDeductibleRepositoryRow)
            Dim result As New List(Of StorageDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_DEDUCTIBLE WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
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
        ''' Storage deductible re-rates for the nightly close.
        ''' </summary>
        Public Function FindStorageDeductibleOpen2(ByVal deductibleNo As String) As List(Of StorageDeductibleRepositoryRow)
            Dim result As New List(Of StorageDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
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
        ''' Storage deductible recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage deductible re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageDeductibleByStatus(ByVal vesselName As String) As List(Of StorageDeductibleRepositoryRow)
            Dim result As New List(Of StorageDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_DEDUCTIBLE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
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
        ''' Storage deductible allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage deductible re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageDeductibleByStatus2(ByVal lineCount As Integer) As List(Of StorageDeductibleRepositoryRow)
            Dim result As New List(Of StorageDeductibleRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, STORAGE_REF, CARGO_CLASS, UPDATED_TS, LIEN_FLAG FROM dbo.STORAGE_DEDUCTIBLE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageDeductibleRepositoryRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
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
        ''' Storage deductible reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As StorageDeductibleRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
