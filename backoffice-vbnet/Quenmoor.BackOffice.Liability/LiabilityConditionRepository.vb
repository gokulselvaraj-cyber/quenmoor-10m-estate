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

    ''' <summary>Liability condition record as stored by the back office.</summary>
    Public Class LiabilityConditionRepositoryRow
        Public Property ConditionNo As String
        Public Property LiabilityRef As String
        Public Property BrokerRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer
        Public Property RatePct As Decimal
        Public Property VoyageRef As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Liability condition approves ahead of the audit cut-off.
    ''' </summary>
    Public Class LiabilityConditionRepository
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
        ''' Liability condition enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition validates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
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
        ''' Liability condition validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability condition reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityConditionByBroker(ByVal ratePct As Decimal) As List(Of LiabilityConditionRepositoryRow)
            Dim result As New List(Of LiabilityConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, LIABILITY_REF, BROKER_REF, APPROVED_FLAG, CREATED_TS FROM dbo.LIABILITY_CONDITION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
