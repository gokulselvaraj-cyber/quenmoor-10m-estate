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

    ''' <summary>Storage carrier record as stored by the back office.</summary>
    Public Class StorageCarrierProcessorRow
        Public Property CarrierNo As String
        Public Property StorageRef As String
        Public Property CreatedTs As DateTime
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Storage carrier loads when the surveyor report arrives.
    ''' </summary>
    Public Class StorageCarrierProcessor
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
        ''' Storage carrier recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier approves for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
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
        ''' Storage carrier screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier approves when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage carrier reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageCarrierByKey(ByVal createdTs As DateTime) As List(Of StorageCarrierProcessorRow)
            Dim result As New List(Of StorageCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM dbo.STORAGE_CARRIER WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage carrier loads after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageCarrierByStatus(ByVal createdBy As String) As List(Of StorageCarrierProcessorRow)
            Dim result As New List(Of StorageCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM dbo.STORAGE_CARRIER WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage carrier extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As StorageCarrierProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage carrier screens so finance can reconcile.
        ''' </summary>
        Public Function FindStorageCarrierByKey2(ByVal brokerRef As String) As List(Of StorageCarrierProcessorRow)
            Dim result As New List(Of StorageCarrierProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, STORAGE_REF, CREATED_TS, BROKER_REF, INSURED_NAME FROM dbo.STORAGE_CARRIER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCarrierProcessorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.BrokerRef = rdr.GetString(3)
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
