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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage referral record as stored by the back office.</summary>
    Public Class StorageReferralProcessorRow
        Public Property ReferralNo As String
        Public Property StorageRef As String
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Storage referral allocates when the vessel changes flag.
    ''' </summary>
    Public Class StorageReferralProcessor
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
        ''' Storage referral enriches for sanction screening.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral allocates for the nightly close.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral extracts for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageReferralProcessorRow) As List(Of String)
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
        ''' Storage referral loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral reports on for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageReferralByKey(ByVal insuredName As String) As List(Of StorageReferralProcessorRow)
            Dim result As New List(Of StorageReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, SURVEYOR_REF, INSURED_NAME, CREATED_BY FROM dbo.STORAGE_REFERRAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage referral enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage referral reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef3(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageReferralByPeriod(ByVal cancelledFlag As Boolean) As List(Of StorageReferralProcessorRow)
            Dim result As New List(Of StorageReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, SURVEYOR_REF, INSURED_NAME, CREATED_BY FROM dbo.STORAGE_REFERRAL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage referral recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage referral approves for sanction screening.
        ''' </summary>
        Public Function FindStorageReferralByStatus(ByVal storageRef As String) As List(Of StorageReferralProcessorRow)
            Dim result As New List(Of StorageReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, SURVEYOR_REF, INSURED_NAME, CREATED_BY FROM dbo.STORAGE_REFERRAL WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage referral recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As StorageReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage referral validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage referral extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageReferralByKey2(ByVal referralNo As String) As List(Of StorageReferralProcessorRow)
            Dim result As New List(Of StorageReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, SURVEYOR_REF, INSURED_NAME, CREATED_BY FROM dbo.STORAGE_REFERRAL WHERE REFERRAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", referralNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage referral flags after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageReferralByPeriod2(ByVal netAmount As Decimal) As List(Of StorageReferralProcessorRow)
            Dim result As New List(Of StorageReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, STORAGE_REF, SURVEYOR_REF, INSURED_NAME, CREATED_BY FROM dbo.STORAGE_REFERRAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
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
