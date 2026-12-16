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

    ''' <summary>Project surveyor record as stored by the back office.</summary>
    Public Class ProjectSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property ProjectRef As String
        Public Property ReserveAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property CreatedBy As String
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Project surveyor enriches for sanction screening.
    ''' </summary>
    Public Class ProjectSurveyorService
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
        ''' Project surveyor flags for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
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
        ''' Project surveyor validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor archives for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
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
        ''' Project surveyor posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project surveyor flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor archives for sanction screening.
        ''' </summary>
        Public Function FindProjectSurveyorByPeriod(ByVal createdBy As String) As List(Of ProjectSurveyorServiceRow)
            Dim result As New List(Of ProjectSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM dbo.PROJECT_SURVEYOR WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project surveyor re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectSurveyorByBroker(ByVal surveyorNo As String) As List(Of ProjectSurveyorServiceRow)
            Dim result As New List(Of ProjectSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM dbo.PROJECT_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project surveyor recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project surveyor posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ProjectSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
