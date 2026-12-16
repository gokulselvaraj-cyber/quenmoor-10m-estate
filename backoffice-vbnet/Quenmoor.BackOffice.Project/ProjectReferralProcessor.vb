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

    ''' <summary>Project referral record as stored by the back office.</summary>
    Public Class ProjectReferralProcessorRow
        Public Property ReferralNo As String
        Public Property ProjectRef As String
        Public Property SurveyorRef As String
        Public Property TreatyRef As String
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property BrokerRef As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Project referral reverses when the surveyor report arrives.
    ''' </summary>
    Public Class ProjectReferralProcessor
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
        ''' Project referral validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral approves for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project referral reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral extracts for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project referral extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral recalculates for sanction screening.
        ''' </summary>
        Public Function FindProjectReferralOpen(ByVal treatyRef As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral loads when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectReferralOpen2(ByVal treatyRef As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectReferralByPeriod(ByVal referralNo As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE REFERRAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", referralNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project referral reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectReferralOpen3(ByVal createdTs As DateTime) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectReferralByBroker(ByVal surveyorRef As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project referral reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As ProjectReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project referral archives for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project referral recalculates for the nightly close.
        ''' </summary>
        Public Function FindProjectReferralByStatus(ByVal createdBy As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectReferralOpen4(ByVal brokerRef As String) As List(Of ProjectReferralProcessorRow)
            Dim result As New List(Of ProjectReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, PROJECT_REF, SURVEYOR_REF, TREATY_REF, PORT_OF_LOADING FROM dbo.PROJECT_REFERRAL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project referral approves for the nightly close.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
