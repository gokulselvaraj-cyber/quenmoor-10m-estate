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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project clause record as stored by the back office.</summary>
    Public Class ProjectClauseProcessorRow
        Public Property ClauseNo As String
        Public Property ProjectRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date
        Public Property CreatedBy As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Project clause reverses for the nightly close.
    ''' </summary>
    Public Class ProjectClauseProcessor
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
        ''' Project clause loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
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
        ''' Project clause re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project clause extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As ProjectClauseProcessorRow) As List(Of String)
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
        ''' Project clause extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectClauseByPeriod(ByVal clauseNo As String) As List(Of ProjectClauseProcessorRow)
            Dim result As New List(Of ProjectClauseProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM dbo.PROJECT_CLAUSE WHERE CLAUSE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", clauseNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectClauseProcessorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
