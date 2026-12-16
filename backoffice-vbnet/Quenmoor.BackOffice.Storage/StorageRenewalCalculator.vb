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

    ''' <summary>Storage renewal record as stored by the back office.</summary>
    Public Class StorageRenewalCalculatorRow
        Public Property RenewalNo As String
        Public Property StorageRef As String
        Public Property PortOfLoading As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property VoyageRef As String
        Public Property LineCount As Integer
        Public Property TreatyRef As String
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Storage renewal flags when the vessel changes flag.
    ''' </summary>
    Public Class StorageRenewalCalculator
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
        ''' Storage renewal loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal archives for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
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
        ''' Storage renewal reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal archives for the nightly close.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal flags for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageRenewalByStatus(ByVal updatedTs As DateTime) As List(Of StorageRenewalCalculatorRow)
            Dim result As New List(Of StorageRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, STORAGE_REF, PORT_OF_LOADING, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_RENEWAL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage renewal reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage renewal approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageRenewalByKey(ByVal portOfLoading As String) As List(Of StorageRenewalCalculatorRow)
            Dim result As New List(Of StorageRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, STORAGE_REF, PORT_OF_LOADING, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_RENEWAL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage renewal loads for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageRenewalByBroker(ByVal cargoClass As String) As List(Of StorageRenewalCalculatorRow)
            Dim result As New List(Of StorageRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, STORAGE_REF, PORT_OF_LOADING, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_RENEWAL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage renewal reports on when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage renewal posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As StorageRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage renewal re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageRenewalOpen(ByVal portOfLoading As String) As List(Of StorageRenewalCalculatorRow)
            Dim result As New List(Of StorageRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, STORAGE_REF, PORT_OF_LOADING, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_RENEWAL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage renewal loads for the claims handler queue.
        ''' </summary>
        Public Function FindStorageRenewalByPeriod(ByVal cargoClass As String) As List(Of StorageRenewalCalculatorRow)
            Dim result As New List(Of StorageRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, STORAGE_REF, PORT_OF_LOADING, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_RENEWAL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRenewalCalculatorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
