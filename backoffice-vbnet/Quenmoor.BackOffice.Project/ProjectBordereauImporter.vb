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

    ''' <summary>Project bordereau record as stored by the back office.</summary>
    Public Class ProjectBordereauImporterRow
        Public Property BordereauNo As String
        Public Property ProjectRef As String
        Public Property CancelledFlag As Boolean
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property InsuredName As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Project bordereau enriches for sanction screening.
    ''' </summary>
    Public Class ProjectBordereauImporter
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
        ''' Project bordereau reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau approves for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectBordereauImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectBordereauByKey(ByVal deductibleAmount As Decimal) As List(Of ProjectBordereauImporterRow)
            Dim result As New List(Of ProjectBordereauImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, PROJECT_REF, CANCELLED_FLAG, CONTACT_EMAIL, VOYAGE_REF FROM dbo.PROJECT_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBordereauImporterRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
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
