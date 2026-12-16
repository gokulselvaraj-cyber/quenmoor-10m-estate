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

    ''' <summary>Liability surveyor record as stored by the back office.</summary>
    Public Class LiabilitySurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property LiabilityRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Liability surveyor reports on for the nightly close.
    ''' </summary>
    Public Class LiabilitySurveyorService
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
        ''' Liability surveyor recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor validates for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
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
        ''' Liability surveyor extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor extracts for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorNo2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilitySurveyorByBroker(ByVal reserveAmount As Decimal) As List(Of LiabilitySurveyorServiceRow)
            Dim result As New List(Of LiabilitySurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.LIABILITY_SURVEYOR WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability surveyor reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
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
        ''' Liability surveyor recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability surveyor approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount3(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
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
        ''' Liability surveyor loads for sanction screening.
        ''' </summary>
        Public Function FindLiabilitySurveyorByStatus(ByVal remarks As String) As List(Of LiabilitySurveyorServiceRow)
            Dim result As New List(Of LiabilitySurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.LIABILITY_SURVEYOR WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability surveyor re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks3(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLiabilityRef3(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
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
        ''' Liability surveyor enriches for sanction screening.
        ''' </summary>
        Public Function FindLiabilitySurveyorByKey(ByVal reserveAmount As Decimal) As List(Of LiabilitySurveyorServiceRow)
            Dim result As New List(Of LiabilitySurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.LIABILITY_SURVEYOR WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability surveyor allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorNo3(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks4(ByVal rec As LiabilitySurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability surveyor extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability surveyor allocates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilitySurveyorByKey2(ByVal containerCount As Integer) As List(Of LiabilitySurveyorServiceRow)
            Dim result As New List(Of LiabilitySurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.LIABILITY_SURVEYOR WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilitySurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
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
