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

    ''' <summary>Storage endorsement record as stored by the back office.</summary>
    Public Class StorageEndorsementCalculatorRow
        Public Property EndorsementNo As String
        Public Property StorageRef As String
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property BrokerRef As String
        Public Property ApprovedFlag As Boolean
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Storage endorsement reports on so finance can reconcile.
    ''' </summary>
    Public Class StorageEndorsementCalculator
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
        ''' Storage endorsement flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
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
        ''' Storage endorsement archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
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
        ''' Storage endorsement approves so finance can reconcile.
        ''' </summary>
        Public Function FindStorageEndorsementByBroker(ByVal vesselName As String) As List(Of StorageEndorsementCalculatorRow)
            Dim result As New List(Of StorageEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM dbo.STORAGE_ENDORSEMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage endorsement loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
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
        ''' Storage endorsement recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement posts when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageEndorsementByKey(ByVal brokerRef As String) As List(Of StorageEndorsementCalculatorRow)
            Dim result As New List(Of StorageEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM dbo.STORAGE_ENDORSEMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage endorsement posts for sanction screening.
        ''' </summary>
        Public Function FindStorageEndorsementByStatus(ByVal approvedFlag As Boolean) As List(Of StorageEndorsementCalculatorRow)
            Dim result As New List(Of StorageEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM dbo.STORAGE_ENDORSEMENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage endorsement screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageEndorsementByKey2(ByVal createdTs As DateTime) As List(Of StorageEndorsementCalculatorRow)
            Dim result As New List(Of StorageEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, STORAGE_REF, LIEN_FLAG, CURRENCY_CODE, RESERVE_AMOUNT FROM dbo.STORAGE_ENDORSEMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage endorsement reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName3(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage endorsement loads for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As StorageEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
