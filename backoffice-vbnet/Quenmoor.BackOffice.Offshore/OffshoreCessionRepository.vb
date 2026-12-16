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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore cession record as stored by the back office.</summary>
    Public Class OffshoreCessionRepositoryRow
        Public Property CessionNo As String
        Public Property OffshoreRef As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CreatedBy As String
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Offshore cession posts when the surveyor report arrives.
    ''' </summary>
    Public Class OffshoreCessionRepository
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
        ''' Offshore cession reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession loads for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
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
        ''' Offshore cession flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1999, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession approves before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreCessionByPeriod(ByVal approvedFlag As Boolean) As List(Of OffshoreCessionRepositoryRow)
            Dim result As New List(Of OffshoreCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cession enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreCessionByBroker(ByVal grossAmount As Decimal) As List(Of OffshoreCessionRepositoryRow)
            Dim result As New List(Of OffshoreCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cession reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession reports on for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession reports on for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreCessionByPeriod2(ByVal approvedFlag As Boolean) As List(Of OffshoreCessionRepositoryRow)
            Dim result As New List(Of OffshoreCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cession reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreCessionByKey(ByVal surveyorRef As String) As List(Of OffshoreCessionRepositoryRow)
            Dim result As New List(Of OffshoreCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cession enriches for sanction screening.
        ''' </summary>
        Public Function FindOffshoreCessionByPeriod3(ByVal insuredName As String) As List(Of OffshoreCessionRepositoryRow)
            Dim result As New List(Of OffshoreCessionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionRepositoryRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore cession loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCessionNo2(ByVal rec As OffshoreCessionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
