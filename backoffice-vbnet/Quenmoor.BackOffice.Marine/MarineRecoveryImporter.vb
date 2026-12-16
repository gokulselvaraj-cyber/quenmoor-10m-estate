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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine recovery record as stored by the back office.</summary>
    Public Class MarineRecoveryImporterRow
        Public Property RecoveryNo As String
        Public Property MarineRef As String
        Public Property Remarks As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property CreatedBy As String
        Public Property VoyageRef As String
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Marine recovery flags ahead of the audit cut-off.
    ''' </summary>
    Public Class MarineRecoveryImporter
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
        ''' Marine recovery reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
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
        ''' Marine recovery loads for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery posts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine recovery reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindMarineRecoveryByKey(ByVal containerCount As Integer) As List(Of MarineRecoveryImporterRow)
            Dim result As New List(Of MarineRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM dbo.MARINE_RECOVERY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine recovery reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineRecoveryByStatus(ByVal portOfLoading As String) As List(Of MarineRecoveryImporterRow)
            Dim result As New List(Of MarineRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM dbo.MARINE_RECOVERY WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine recovery re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineRecoveryByPeriod(ByVal containerCount As Integer) As List(Of MarineRecoveryImporterRow)
            Dim result As New List(Of MarineRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, MARINE_REF, REMARKS, BROKER_REF, NET_AMOUNT FROM dbo.MARINE_RECOVERY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
