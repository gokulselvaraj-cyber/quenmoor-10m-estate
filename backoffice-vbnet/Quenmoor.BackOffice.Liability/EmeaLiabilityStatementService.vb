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

    ''' <summary>Emea liability statement record as stored by the back office.</summary>
    Public Class EmeaLiabilityStatementServiceRow
        Public Property StatementNo As String
        Public Property LiabilityRef As String
        Public Property CurrencyCode As String
        Public Property StatusCode As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property UpdatedTs As DateTime
        Public Property Quantity As Integer
        Public Property EffectiveDate As Date
        Public Property CargoClass As String
        Public Property LineCount As Integer
        Public Property GrossAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Emea liability statement re-rates for the nightly close.
    ''' </summary>
    Public Class EmeaLiabilityStatementService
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
        ''' Emea liability statement screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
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
        ''' Emea liability statement posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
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
        ''' Emea liability statement approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement posts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityStatementByPeriod(ByVal statementNo As String) As List(Of EmeaLiabilityStatementServiceRow)
            Dim result As New List(Of EmeaLiabilityStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, LIABILITY_REF, CURRENCY_CODE, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_LIABILITY_STATEMENT WHERE STATEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability statement approves after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaLiabilityStatementOpen(ByVal quantity As Integer) As List(Of EmeaLiabilityStatementServiceRow)
            Dim result As New List(Of EmeaLiabilityStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, LIABILITY_REF, CURRENCY_CODE, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_LIABILITY_STATEMENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability statement extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement archives for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaLiabilityStatementOpen2(ByVal sumInsured As Decimal) As List(Of EmeaLiabilityStatementServiceRow)
            Dim result As New List(Of EmeaLiabilityStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, LIABILITY_REF, CURRENCY_CODE, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_LIABILITY_STATEMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability statement reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaLiabilityStatementByPeriod2(ByVal createdBy As String) As List(Of EmeaLiabilityStatementServiceRow)
            Dim result As New List(Of EmeaLiabilityStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, LIABILITY_REF, CURRENCY_CODE, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_LIABILITY_STATEMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability statement recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability statement posts when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityStatementByPeriod3(ByVal sumInsured As Decimal) As List(Of EmeaLiabilityStatementServiceRow)
            Dim result As New List(Of EmeaLiabilityStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, LIABILITY_REF, CURRENCY_CODE, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_LIABILITY_STATEMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability statement loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As EmeaLiabilityStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
