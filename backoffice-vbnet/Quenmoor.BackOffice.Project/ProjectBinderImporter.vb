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

    ''' <summary>Project binder record as stored by the back office.</summary>
    Public Class ProjectBinderImporterRow
        Public Property BinderNo As String
        Public Property ProjectRef As String
        Public Property InsuredName As String
        Public Property EffectiveDate As Date
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String
        Public Property CargoClass As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Project binder reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class ProjectBinderImporter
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
        ''' Project binder recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder reverses for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder screens for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder allocates for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project binder reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As ProjectBinderImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project binder loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectBinderByBroker(ByVal binderNo As String) As List(Of ProjectBinderImporterRow)
            Dim result As New List(Of ProjectBinderImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM dbo.PROJECT_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBinderImporterRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project binder posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project binder allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project binder posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectBinderByStatus(ByVal surveyorRef As String) As List(Of ProjectBinderImporterRow)
            Dim result As New List(Of ProjectBinderImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM dbo.PROJECT_BINDER WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBinderImporterRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project binder flags for the nightly close.
        ''' </summary>
        Public Function FindProjectBinderByKey(ByVal cargoClass As String) As List(Of ProjectBinderImporterRow)
            Dim result As New List(Of ProjectBinderImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM dbo.PROJECT_BINDER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBinderImporterRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project binder re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectBinderOpen(ByVal effectiveDate As Date) As List(Of ProjectBinderImporterRow)
            Dim result As New List(Of ProjectBinderImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM dbo.PROJECT_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBinderImporterRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project binder validates for sanction screening.
        ''' </summary>
        Public Function FindProjectBinderOpen2(ByVal effectiveDate As Date) As List(Of ProjectBinderImporterRow)
            Dim result As New List(Of ProjectBinderImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM dbo.PROJECT_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectBinderImporterRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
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
