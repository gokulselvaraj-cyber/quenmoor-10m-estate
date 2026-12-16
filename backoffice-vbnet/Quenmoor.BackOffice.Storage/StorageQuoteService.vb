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

    ''' <summary>Storage quote record as stored by the back office.</summary>
    Public Class StorageQuoteServiceRow
        Public Property QuoteNo As String
        Public Property StorageRef As String
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage quote approves for the nightly close.
    ''' </summary>
    Public Class StorageQuoteService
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
        ''' Storage quote allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote flags for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote extracts for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageQuoteServiceRow) As List(Of String)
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
        ''' Storage quote reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage quote screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage quote reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage quote reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindStorageQuoteByKey(ByVal quoteNo As String) As List(Of StorageQuoteServiceRow)
            Dim result As New List(Of StorageQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, STORAGE_REF, CREATED_TS, SURVEYOR_REF, APPROVED_FLAG FROM dbo.STORAGE_QUOTE WHERE QUOTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quoteNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage quote extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageQuoteByKey2(ByVal approvedFlag As Boolean) As List(Of StorageQuoteServiceRow)
            Dim result As New List(Of StorageQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, STORAGE_REF, CREATED_TS, SURVEYOR_REF, APPROVED_FLAG FROM dbo.STORAGE_QUOTE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage quote recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As StorageQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
