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

    ''' <summary>Storage adjuster record as stored by the back office.</summary>
    Public Class StorageAdjusterRepositoryRow
        Public Property AdjusterNo As String
        Public Property StorageRef As String
        Public Property PortOfLoading As String
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property RatePct As Decimal
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property StatusCode As String
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Storage adjuster allocates when the vessel changes flag.
    ''' </summary>
    Public Class StorageAdjusterRepository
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
        ''' Storage adjuster enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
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
        ''' Storage adjuster reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster extracts for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageAdjusterOpen(ByVal voyageRef As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageAdjusterByPeriod(ByVal remarks As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage adjuster archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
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
        ''' Storage adjuster posts before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageAdjusterByPeriod2(ByVal voyageRef As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageAdjusterOpen2(ByVal cargoClass As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage adjuster allocates for the nightly close.
        ''' </summary>
        Public Function FindStorageAdjusterByKey(ByVal statusCode As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageAdjusterByPeriod3(ByVal statusCode As String) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage adjuster screens for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster flags for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef3(ByVal rec As StorageAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage adjuster extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageAdjusterByKey2(ByVal reserveAmount As Decimal) As List(Of StorageAdjusterRepositoryRow)
            Dim result As New List(Of StorageAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, STORAGE_REF, PORT_OF_LOADING, LIEN_FLAG, CARGO_CLASS FROM dbo.STORAGE_ADJUSTER WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.CargoClass = rdr.GetString(4)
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
