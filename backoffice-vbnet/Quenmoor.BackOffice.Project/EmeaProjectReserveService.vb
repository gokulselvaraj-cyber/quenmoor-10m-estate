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

    ''' <summary>Emea project reserve record as stored by the back office.</summary>
    Public Class EmeaProjectReserveServiceRow
        Public Property ReserveNo As String
        Public Property ProjectRef As String
        Public Property ContactEmail As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property TaxAmount As Decimal
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Emea project reserve loads once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaProjectReserveService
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
        ''' Emea project reserve reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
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
        ''' Emea project reserve re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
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
        ''' Emea project reserve flags so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaProjectReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project reserve recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaProjectReserveOpen(ByVal reserveNo As String) As List(Of EmeaProjectReserveServiceRow)
            Dim result As New List(Of EmeaProjectReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, PROJECT_REF, CONTACT_EMAIL, TREATY_REF, RATE_PCT FROM dbo.EMEA_PROJECT_RESERVE WHERE RESERVE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
