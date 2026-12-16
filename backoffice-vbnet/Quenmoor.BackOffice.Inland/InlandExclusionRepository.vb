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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland exclusion record as stored by the back office.</summary>
    Public Class InlandExclusionRepositoryRow
        Public Property ExclusionNo As String
        Public Property InlandRef As String
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property CurrencyCode As String
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property CountryCode As String
        Public Property SumInsured As Decimal
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Inland exclusion archives for the claims handler queue.
    ''' </summary>
    Public Class InlandExclusionRepository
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
        ''' Inland exclusion screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion extracts for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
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
        ''' Inland exclusion screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland exclusion reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandExclusionByBroker(ByVal exclusionNo As String) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland exclusion allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandExclusionOpen(ByVal exclusionNo As String) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland exclusion re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As InlandExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland exclusion enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandExclusionByBroker2(ByVal sumInsured As Decimal) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland exclusion reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland exclusion re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandExclusionOpen2(ByVal countryCode As String) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland exclusion posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandExclusionByKey(ByVal brokerRef As String) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland exclusion reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland exclusion reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindInlandExclusionOpen3(ByVal exclusionNo As String) As List(Of InlandExclusionRepositoryRow)
            Dim result As New List(Of InlandExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM dbo.INLAND_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandExclusionRepositoryRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
