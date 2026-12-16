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

    ''' <summary>Storage retrocession record as stored by the back office.</summary>
    Public Class StorageRetrocessionServiceRow
        Public Property RetrocessionNo As String
        Public Property StorageRef As String
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property Quantity As Integer
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property CreatedTs As DateTime
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Storage retrocession reverses for sanction screening.
    ''' </summary>
    Public Class StorageRetrocessionService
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
        ''' Storage retrocession loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession approves for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage retrocession extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageRetrocessionOpen(ByVal cargoClass As String) As List(Of StorageRetrocessionServiceRow)
            Dim result As New List(Of StorageRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM dbo.STORAGE_RETROCESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage retrocession approves for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage retrocession screens for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage retrocession validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageRetrocessionByStatus(ByVal treatyRef As String) As List(Of StorageRetrocessionServiceRow)
            Dim result As New List(Of StorageRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM dbo.STORAGE_RETROCESSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage retrocession flags for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage retrocession archives for the nightly close.
        ''' </summary>
        Public Function FindStorageRetrocessionByStatus2(ByVal updatedTs As DateTime) As List(Of StorageRetrocessionServiceRow)
            Dim result As New List(Of StorageRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM dbo.STORAGE_RETROCESSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage retrocession extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageRetrocessionByStatus3(ByVal createdTs As DateTime) As List(Of StorageRetrocessionServiceRow)
            Dim result As New List(Of StorageRetrocessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, STORAGE_REF, VESSEL_NAME, BROKER_REF, QUANTITY FROM dbo.STORAGE_RETROCESSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRetrocessionServiceRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage retrocession enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateRetrocessionNo2(ByVal rec As StorageRetrocessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
