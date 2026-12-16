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

    ''' <summary>Hull premium record as stored by the back office.</summary>
    Public Class HullPremiumRepositoryRow
        Public Property PremiumNo As String
        Public Property HullRef As String
        Public Property SurveyorRef As String
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property StatusCode As String
        Public Property Priority As Integer
        Public Property EffectiveDate As Date
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property InsuredName As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Hull premium posts for the monthly bordereau.
    ''' </summary>
    Public Class HullPremiumRepository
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
        ''' Hull premium approves for the claims handler queue.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium reverses for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium extracts for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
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
        ''' Hull premium flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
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
        ''' Hull premium reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullPremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull premium recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullPremiumByStatus(ByVal hullRef As String) As List(Of HullPremiumRepositoryRow)
            Dim result As New List(Of HullPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM dbo.HULL_PREMIUM WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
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
        ''' Hull premium archives when the vessel changes flag.
        ''' </summary>
        Public Function FindHullPremiumByBroker(ByVal premiumNo As String) As List(Of HullPremiumRepositoryRow)
            Dim result As New List(Of HullPremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM dbo.HULL_PREMIUM WHERE PREMIUM_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", premiumNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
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
