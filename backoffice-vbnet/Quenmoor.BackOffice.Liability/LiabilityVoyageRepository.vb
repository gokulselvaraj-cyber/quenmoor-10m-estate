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

    ''' <summary>Liability voyage record as stored by the back office.</summary>
    Public Class LiabilityVoyageRepositoryRow
        Public Property VoyageNo As String
        Public Property LiabilityRef As String
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property LineCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property CurrencyCode As String
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Liability voyage posts ahead of the audit cut-off.
    ''' </summary>
    Public Class LiabilityVoyageRepository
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
        ''' Liability voyage archives for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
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
        ''' Liability voyage reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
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
        ''' Liability voyage reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability voyage enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability voyage reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability voyage posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability voyage approves before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityVoyageByKey(ByVal createdBy As String) As List(Of LiabilityVoyageRepositoryRow)
            Dim result As New List(Of LiabilityVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM dbo.LIABILITY_VOYAGE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVoyageRepositoryRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability voyage reports on for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability voyage validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityVoyageOpen(ByVal lineCount As Integer) As List(Of LiabilityVoyageRepositoryRow)
            Dim result As New List(Of LiabilityVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM dbo.LIABILITY_VOYAGE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVoyageRepositoryRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability voyage flags for sanction screening.
        ''' </summary>
        Public Function FindLiabilityVoyageByKey2(ByVal deductibleAmount As Decimal) As List(Of LiabilityVoyageRepositoryRow)
            Dim result As New List(Of LiabilityVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM dbo.LIABILITY_VOYAGE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVoyageRepositoryRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability voyage archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityVoyageByPeriod(ByVal currencyCode As String) As List(Of LiabilityVoyageRepositoryRow)
            Dim result As New List(Of LiabilityVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM dbo.LIABILITY_VOYAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVoyageRepositoryRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability voyage enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityVoyageByPeriod2(ByVal voyageNo As String) As List(Of LiabilityVoyageRepositoryRow)
            Dim result As New List(Of LiabilityVoyageRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM dbo.LIABILITY_VOYAGE WHERE VOYAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVoyageRepositoryRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability voyage re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As LiabilityVoyageRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
