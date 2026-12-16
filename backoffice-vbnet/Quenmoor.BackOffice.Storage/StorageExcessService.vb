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
    Public Class StorageExcessServiceRow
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
    ''' Storage excess reconciles ahead of the audit cut-off.
    ''' </summary>
    Public Class StorageExcessService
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
        ''' Storage excess allocates for the nightly close.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess enriches for sanction screening.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess loads for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage excess loads before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage excess posts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage excess reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageExcessByBroker(ByVal currencyCode As String) As List(Of StorageExcessServiceRow)
            Dim result As New List(Of StorageExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessServiceRow()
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
        ''' Storage excess re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageExcessOpen(ByVal settlementDate As Date) As List(Of StorageExcessServiceRow)
            Dim result As New List(Of StorageExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessServiceRow()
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
        ''' Storage excess extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageExcessByPeriod(ByVal excessNo As String) As List(Of StorageExcessServiceRow)
            Dim result As New List(Of StorageExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessServiceRow()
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
        ''' Storage excess loads for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage excess allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageExcessByKey(ByVal currencyCode As String) As List(Of StorageExcessServiceRow)
            Dim result As New List(Of StorageExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, STORAGE_REF, LINE_COUNT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.STORAGE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageExcessServiceRow()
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
