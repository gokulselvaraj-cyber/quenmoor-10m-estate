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

    ''' <summary>Emea project exclusion record as stored by the back office.</summary>
    Public Class EmeaProjectExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property ProjectRef As String
        Public Property UpdatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String
        Public Property ExpiryDate As Date
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea project exclusion recalculates for sanction screening.
    ''' </summary>
    Public Class EmeaProjectExclusionService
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
        ''' Emea project exclusion posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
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
        ''' Emea project exclusion approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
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
        ''' Emea project exclusion archives for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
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
        ''' Emea project exclusion allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exclusion enriches for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectExclusionByPeriod(ByVal containerCount As Integer) As List(Of EmeaProjectExclusionServiceRow)
            Dim result As New List(Of EmeaProjectExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, UPDATED_TS, SURVEYOR_REF, PORT_OF_DISCHARGE FROM dbo.EMEA_PROJECT_EXCLUSION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exclusion flags for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaProjectExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
