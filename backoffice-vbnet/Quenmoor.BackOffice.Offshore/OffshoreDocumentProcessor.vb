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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore document record as stored by the back office.</summary>
    Public Class OffshoreDocumentProcessorRow
        Public Property DocumentNo As String
        Public Property OffshoreRef As String
        Public Property LineCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property CreatedBy As String
        Public Property PerilCode As String
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore document screens for the claims handler queue.
    ''' </summary>
    Public Class OffshoreDocumentProcessor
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
        ''' Offshore document screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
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
        ''' Offshore document approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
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
        ''' Offshore document reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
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
        ''' Offshore document re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreDocumentByStatus(ByVal documentNo As String) As List(Of OffshoreDocumentProcessorRow)
            Dim result As New List(Of OffshoreDocumentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentProcessorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore document reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore document reconciles before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore document reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreDocumentByPeriod(ByVal documentNo As String) As List(Of OffshoreDocumentProcessorRow)
            Dim result As New List(Of OffshoreDocumentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentProcessorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore document posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreDocumentByPeriod2(ByVal cancelledFlag As Boolean) As List(Of OffshoreDocumentProcessorRow)
            Dim result As New List(Of OffshoreDocumentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentProcessorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore document approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreDocumentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreDocumentByBroker(ByVal createdBy As String) As List(Of OffshoreDocumentProcessorRow)
            Dim result As New List(Of OffshoreDocumentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentProcessorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
