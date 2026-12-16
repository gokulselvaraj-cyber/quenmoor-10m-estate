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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine surveyor record as stored by the back office.</summary>
    Public Class MarineSurveyorRepositoryRow
        Public Property SurveyorNo As String
        Public Property MarineRef As String
        Public Property CountryCode As String
        Public Property EffectiveDate As Date
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Marine surveyor flags for the quarter-end accrual.
    ''' </summary>
    Public Class MarineSurveyorRepository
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
        ''' Marine surveyor posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor flags for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Marine surveyor re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineSurveyorOpen(ByVal surveyorNo As String) As List(Of MarineSurveyorRepositoryRow)
            Dim result As New List(Of MarineSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, COUNTRY_CODE, EFFECTIVE_DATE, STATUS_CODE FROM dbo.MARINE_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine surveyor extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineSurveyorByBroker(ByVal sumInsured As Decimal) As List(Of MarineSurveyorRepositoryRow)
            Dim result As New List(Of MarineSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, COUNTRY_CODE, EFFECTIVE_DATE, STATUS_CODE FROM dbo.MARINE_SURVEYOR WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine surveyor screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine surveyor recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine surveyor validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine surveyor approves for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor re-rates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine surveyor archives for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine surveyor posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateMarineRef3(ByVal rec As MarineSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine surveyor screens for the nightly close.
        ''' </summary>
        Public Function FindMarineSurveyorByStatus(ByVal statusCode As String) As List(Of MarineSurveyorRepositoryRow)
            Dim result As New List(Of MarineSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, COUNTRY_CODE, EFFECTIVE_DATE, STATUS_CODE FROM dbo.MARINE_SURVEYOR WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.StatusCode = rdr.GetString(4)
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
