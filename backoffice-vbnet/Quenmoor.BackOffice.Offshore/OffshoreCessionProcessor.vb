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
    Public Class OffshoreCessionProcessorRow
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
    ''' Offshore cession enriches when the surveyor report arrives.
    ''' </summary>
    Public Class OffshoreCessionProcessor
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
        ''' Offshore cession archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession approves for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore cession allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreCessionByPeriod(ByVal createdBy As String) As List(Of OffshoreCessionProcessorRow)
            Dim result As New List(Of OffshoreCessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionProcessorRow()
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
        ''' Offshore cession reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession posts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As OffshoreCessionProcessorRow) As List(Of String)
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
        ''' Offshore cession flags for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreCessionByBroker(ByVal cessionNo As String) As List(Of OffshoreCessionProcessorRow)
            Dim result As New List(Of OffshoreCessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionProcessorRow()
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
        ''' Offshore cession reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore cession allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreCessionByPeriod2(ByVal insuredName As String) As List(Of OffshoreCessionProcessorRow)
            Dim result As New List(Of OffshoreCessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionProcessorRow()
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
        ''' Offshore cession reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreCessionByBroker2(ByVal approvedFlag As Boolean) As List(Of OffshoreCessionProcessorRow)
            Dim result As New List(Of OffshoreCessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM dbo.OFFSHORE_CESSION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCessionProcessorRow()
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
        ''' Offshore cession extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore cession allocates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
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
