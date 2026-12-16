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

    ''' <summary>Storage excess record as stored by the back office.</summary>
    Public Class StorageExcessProcessorRow
        Public Property ExcessNo As String
        Public Property StorageRef As String
        Public Property LineCount As Integer
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property InsuredName As String
        Public Property SettlementDate As Date
        Public Property BrokerRef As String
        Public Property TreatyRef As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Storage excess enriches for the quarter-end accrual.
    ''' </summary>
    Public Class StorageExcessProcessor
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
        ''' Storage excess extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess reverses for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageExcessProcessorRow) As List(Of String)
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
        ''' Storage excess re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageExcessByBroker(ByVal storageRef As String) As List(Of StorageExcessProcessorRow)
            Dim result As New List(Of StorageExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage excess flags for the nightly close.
        ''' </summary>
        Public Function FindStorageExcessOpen(ByVal brokerRef As String) As List(Of StorageExcessProcessorRow)
            Dim result As New List(Of StorageExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage excess enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage excess extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As StorageExcessProcessorRow) As List(Of String)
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
        ''' Storage excess screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExcessNo2(ByVal rec As StorageExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess screens before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageExcessByBroker2(ByVal currencyCode As String) As List(Of StorageExcessProcessorRow)
            Dim result As New List(Of StorageExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage excess extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageExcessOpen2(ByVal portOfDischarge As String) As List(Of StorageExcessProcessorRow)
            Dim result As New List(Of StorageExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
