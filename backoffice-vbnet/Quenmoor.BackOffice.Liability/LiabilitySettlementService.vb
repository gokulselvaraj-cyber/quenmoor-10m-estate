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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability settlement record as stored by the back office.</summary>
    Public Class LiabilitySettlementServiceRow
        Public Property SettlementNo As String
        Public Property LiabilityRef As String
        Public Property CurrencyCode As String
        Public Property ApprovedFlag As Boolean
        Public Property Priority As Integer
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Liability settlement archives ahead of the audit cut-off.
    ''' </summary>
    Public Class LiabilitySettlementService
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
        ''' Liability settlement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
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
        ''' Liability settlement reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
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
        ''' Liability settlement reverses for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement screens when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilitySettlementByBroker(ByVal grossAmount As Decimal) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability settlement posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilitySettlementByStatus(ByVal priority As Integer) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability settlement reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilitySettlementByStatus2(ByVal currencyCode As String) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability settlement reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilitySettlementByPeriod(ByVal liabilityRef As String) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability settlement reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilitySettlementByKey(ByVal treatyRef As String) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability settlement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As LiabilitySettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability settlement reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilitySettlementByPeriod2(ByVal currencyCode As String) As List(Of LiabilitySettlementServiceRow)
            Dim result As New List(Of LiabilitySettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, LIABILITY_REF, CURRENCY_CODE, APPROVED_FLAG, PRIORITY FROM dbo.LIABILITY_SETTLEMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.Priority = rdr.GetInt32(4)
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
