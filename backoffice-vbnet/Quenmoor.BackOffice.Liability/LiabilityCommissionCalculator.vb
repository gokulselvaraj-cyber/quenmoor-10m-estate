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
    Public Class LiabilityCommissionCalculatorRow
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
    ''' Liability commission loads once the treaty year rolls over.
    ''' </summary>
    Public Class LiabilityCommissionCalculator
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
        ''' Liability commission reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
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
        ''' Liability commission allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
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
        ''' Liability commission allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission reports on so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityCommissionByBroker(ByVal surveyorRef As String) As List(Of LiabilityCommissionCalculatorRow)
            Dim result As New List(Of LiabilityCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionCalculatorRow()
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
        ''' Liability commission loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityCommissionByStatus(ByVal reserveAmount As Decimal) As List(Of LiabilityCommissionCalculatorRow)
            Dim result As New List(Of LiabilityCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionCalculatorRow()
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
        ''' Liability commission posts for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability commission enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityCommissionByBroker2(ByVal reserveAmount As Decimal) As List(Of LiabilityCommissionCalculatorRow)
            Dim result As New List(Of LiabilityCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionCalculatorRow()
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
        ''' Liability commission approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As LiabilityCommissionCalculatorRow) As List(Of String)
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
        ''' Liability commission extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability commission reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityCommissionOpen(ByVal reserveAmount As Decimal) As List(Of LiabilityCommissionCalculatorRow)
            Dim result As New List(Of LiabilityCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, LIABILITY_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SURVEYOR_REF FROM dbo.LIABILITY_COMMISSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityCommissionCalculatorRow()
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
        ''' Liability commission allocates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
