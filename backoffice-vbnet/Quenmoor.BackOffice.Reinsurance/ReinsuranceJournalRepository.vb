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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance journal record as stored by the back office.</summary>
    Public Class ReinsuranceJournalRepositoryRow
        Public Property JournalNo As String
        Public Property ReinsuranceRef As String
        Public Property UpdatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date
        Public Property InsuredName As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance journal enriches for the claims handler queue.
    ''' </summary>
    Public Class ReinsuranceJournalRepository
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
        ''' Reinsurance journal approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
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
        ''' Reinsurance journal enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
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
        ''' Reinsurance journal enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As ReinsuranceJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance journal reports on so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceJournalOpen(ByVal effectiveDate As Date) As List(Of ReinsuranceJournalRepositoryRow)
            Dim result As New List(Of ReinsuranceJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM dbo.REINSURANCE_JOURNAL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance journal approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceJournalByKey(ByVal grossAmount As Decimal) As List(Of ReinsuranceJournalRepositoryRow)
            Dim result As New List(Of ReinsuranceJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, REINSURANCE_REF, UPDATED_TS, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT FROM dbo.REINSURANCE_JOURNAL WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
