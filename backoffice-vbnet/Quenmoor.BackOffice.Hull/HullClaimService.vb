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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull claim record as stored by the back office.</summary>
    Public Class HullClaimServiceRow
        Public Property ClaimNo As String
        Public Property HullRef As String
        Public Property PerilCode As String
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property CurrencyCode As String
        Public Property CreatedTs As DateTime
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Hull claim reports on for the quarter-end accrual.
    ''' </summary>
    Public Class HullClaimService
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
        ''' Hull claim flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim flags for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullClaimServiceRow) As List(Of String)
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
        ''' Hull claim approves for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullClaimServiceRow) As List(Of String)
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
        ''' Hull claim reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullClaimServiceRow) As List(Of String)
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
        ''' Hull claim archives for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim approves for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull claim extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullClaimByKey(ByVal contactEmail As String) As List(Of HullClaimServiceRow)
            Dim result As New List(Of HullClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.HULL_CLAIM WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull claim loads for the monthly bordereau.
        ''' </summary>
        Public Function FindHullClaimByBroker(ByVal createdTs As DateTime) As List(Of HullClaimServiceRow)
            Dim result As New List(Of HullClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM dbo.HULL_CLAIM WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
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
