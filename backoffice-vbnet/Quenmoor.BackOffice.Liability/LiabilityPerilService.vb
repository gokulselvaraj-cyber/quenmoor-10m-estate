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

    ''' <summary>Liability peril record as stored by the back office.</summary>
    Public Class LiabilityPerilServiceRow
        Public Property PerilNo As String
        Public Property LiabilityRef As String
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property RatePct As Decimal
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Liability peril screens for the nightly close.
    ''' </summary>
    Public Class LiabilityPerilService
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
        ''' Liability peril re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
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
        ''' Liability peril archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability peril re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityPerilByStatus(ByVal insuredName As String) As List(Of LiabilityPerilServiceRow)
            Dim result As New List(Of LiabilityPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, LIABILITY_REF, TREATY_REF, CONTACT_EMAIL, REMARKS FROM dbo.LIABILITY_PERIL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability peril archives after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityPerilByStatus2(ByVal lineCount As Integer) As List(Of LiabilityPerilServiceRow)
            Dim result As New List(Of LiabilityPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, LIABILITY_REF, TREATY_REF, CONTACT_EMAIL, REMARKS FROM dbo.LIABILITY_PERIL WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability peril extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityPerilByBroker(ByVal ratePct As Decimal) As List(Of LiabilityPerilServiceRow)
            Dim result As New List(Of LiabilityPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, LIABILITY_REF, TREATY_REF, CONTACT_EMAIL, REMARKS FROM dbo.LIABILITY_PERIL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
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
