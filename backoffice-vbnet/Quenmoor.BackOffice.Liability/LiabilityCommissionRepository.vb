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

    ''' <summary>Liability commission record as stored by the back office.</summary>
    Public Class LiabilityCommissionRepositoryRow
        Public Property CommissionNo As String
        Public Property LiabilityRef As String
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property CreatedBy As String
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property EffectiveDate As Date
        Public Property StatusCode As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability commission extracts after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityCommissionRepository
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
        ''' Liability commission reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission loads for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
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
        ''' Liability commission approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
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
        ''' Liability commission validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission enriches for the nightly close.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityCommissionOpen(ByVal priority As Integer) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability commission validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityCommissionOpen2(ByVal liabilityRef As String) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability commission re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityCommissionByPeriod(ByVal surveyorRef As String) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability commission approves for the nightly close.
        ''' </summary>
        Public Function FindLiabilityCommissionByKey(ByVal grossAmount As Decimal) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability commission posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As LiabilityCommissionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityCommissionByPeriod2(ByVal priority As Integer) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability commission re-rates for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityCommissionByKey2(ByVal createdBy As String) As List(Of LiabilityCommissionRepositoryRow)
            Dim result As New List(Of LiabilityCommissionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionRepositoryRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
