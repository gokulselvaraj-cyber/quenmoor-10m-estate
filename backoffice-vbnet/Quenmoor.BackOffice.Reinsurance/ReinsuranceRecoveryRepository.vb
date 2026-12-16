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

    ''' <summary>Reinsurance recovery record as stored by the back office.</summary>
    Public Class ReinsuranceRecoveryRepositoryRow
        Public Property RecoveryNo As String
        Public Property ReinsuranceRef As String
        Public Property ExpiryDate As Date
        Public Property Priority As Integer
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property VesselName As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Reinsurance recovery flags so finance can reconcile.
    ''' </summary>
    Public Class ReinsuranceRecoveryRepository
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
        ''' Reinsurance recovery validates for the nightly close.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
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
        ''' Reinsurance recovery approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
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
        ''' Reinsurance recovery flags for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance recovery reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceRecoveryByKey(ByVal lienFlag As Boolean) As List(Of ReinsuranceRecoveryRepositoryRow)
            Dim result As New List(Of ReinsuranceRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, REINSURANCE_REF, EXPIRY_DATE, PRIORITY, LINE_COUNT FROM dbo.REINSURANCE_RECOVERY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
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
