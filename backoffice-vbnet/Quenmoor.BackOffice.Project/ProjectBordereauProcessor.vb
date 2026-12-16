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
    Public Class ProjectBordereauProcessorRow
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
    ''' Project bordereau posts ahead of the audit cut-off.
    ''' </summary>
    Public Class ProjectBordereauProcessor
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
        ''' Project bordereau posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau archives for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau flags for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project bordereau screens after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectBordereauByStatus(ByVal insuredName As String) As List(Of ProjectBordereauProcessorRow)
            Dim result As New List(Of ProjectBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, PROJECT_REF, CANCELLED_FLAG, CONTACT_EMAIL, VOYAGE_REF FROM dbo.PROJECT_BORDEREAU WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBordereauProcessorRow()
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

        ''' <summary>
        ''' Project bordereau flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project bordereau loads so finance can reconcile.
        ''' </summary>
        Public Function FindProjectBordereauOpen(ByVal bordereauNo As String) As List(Of ProjectBordereauProcessorRow)
            Dim result As New List(Of ProjectBordereauProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, PROJECT_REF, CANCELLED_FLAG, CONTACT_EMAIL, VOYAGE_REF FROM dbo.PROJECT_BORDEREAU WHERE BORDEREAU_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", bordereauNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBordereauProcessorRow()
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

        ''' <summary>
        ''' Project bordereau allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As ProjectBordereauProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
