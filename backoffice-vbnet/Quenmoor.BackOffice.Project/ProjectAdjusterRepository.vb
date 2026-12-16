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

    ''' <summary>Project adjuster record as stored by the back office.</summary>
    Public Class ProjectAdjusterRepositoryRow
        Public Property AdjusterNo As String
        Public Property ProjectRef As String
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property Quantity As Integer
        Public Property SurveyorRef As String
        Public Property ContainerCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Project adjuster archives for sanction screening.
    ''' </summary>
    Public Class ProjectAdjusterRepository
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
        ''' Project adjuster enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster screens for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster extracts for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectAdjusterRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project adjuster screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectAdjusterByBroker(ByVal quantity As Integer) As List(Of ProjectAdjusterRepositoryRow)
            Dim result As New List(Of ProjectAdjusterRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, PROJECT_REF, PORT_OF_LOADING, INSURED_NAME, LIEN_FLAG FROM dbo.PROJECT_ADJUSTER WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAdjusterRepositoryRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
