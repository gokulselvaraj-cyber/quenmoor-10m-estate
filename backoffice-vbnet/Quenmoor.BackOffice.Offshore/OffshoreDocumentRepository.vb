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
    Public Class OffshoreDocumentRepositoryRow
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
    ''' Offshore document reconciles for the claims handler queue.
    ''' </summary>
    Public Class OffshoreDocumentRepository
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
        ''' Offshore document enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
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
        ''' Offshore document re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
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
        ''' Offshore document allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document loads for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reports on for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreDocumentByKey(ByVal perilCode As String) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document archives for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreDocumentByStatus(ByVal createdTs As DateTime) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document loads so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreDocumentByPeriod(ByVal settlementDate As Date) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document reports on for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore document flags for sanction screening.
        ''' </summary>
        Public Function FindOffshoreDocumentByPeriod2(ByVal reserveAmount As Decimal) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document screens for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount3(ByVal rec As OffshoreDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore document re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore document re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreDocumentByBroker(ByVal ratePct As Decimal) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document approves for the nightly close.
        ''' </summary>
        Public Function FindOffshoreDocumentByStatus2(ByVal offshoreRef As String) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document archives so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreDocumentOpen(ByVal documentNo As String) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
        ''' Offshore document screens after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreDocumentByPeriod3(ByVal createdBy As String) As List(Of OffshoreDocumentRepositoryRow)
            Dim result As New List(Of OffshoreDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_DOCUMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreDocumentRepositoryRow()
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
