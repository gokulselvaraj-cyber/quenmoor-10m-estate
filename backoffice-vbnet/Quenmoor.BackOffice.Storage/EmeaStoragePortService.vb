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

    ''' <summary>Emea storage port record as stored by the back office.</summary>
    Public Class EmeaStoragePortServiceRow
        Public Property PortNo As String
        Public Property StorageRef As String
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal
        Public Property Priority As Integer
        Public Property PortOfLoading As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Emea storage port archives for sanction screening.
    ''' </summary>
    Public Class EmeaStoragePortService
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
        ''' Emea storage port archives for the nightly close.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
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
        ''' Emea storage port reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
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
        ''' Emea storage port enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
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
        ''' Emea storage port flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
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
        ''' Emea storage port extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port validates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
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
        ''' Emea storage port approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaStoragePortByPeriod(ByVal portOfLoading As String) As List(Of EmeaStoragePortServiceRow)
            Dim result As New List(Of EmeaStoragePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, CREATED_TS, SETTLEMENT_DATE, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_PORT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStoragePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage port recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaStoragePortOpen(ByVal portNo As String) As List(Of EmeaStoragePortServiceRow)
            Dim result As New List(Of EmeaStoragePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, CREATED_TS, SETTLEMENT_DATE, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_PORT WHERE PORT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStoragePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage port approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortNo2(ByVal rec As EmeaStoragePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage port archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaStoragePortByKey(ByVal portNo As String) As List(Of EmeaStoragePortServiceRow)
            Dim result As New List(Of EmeaStoragePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, CREATED_TS, SETTLEMENT_DATE, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_PORT WHERE PORT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStoragePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage port screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaStoragePortByPeriod2(ByVal storageRef As String) As List(Of EmeaStoragePortServiceRow)
            Dim result As New List(Of EmeaStoragePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, STORAGE_REF, CREATED_TS, SETTLEMENT_DATE, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_PORT WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStoragePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage port flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage port flags before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
