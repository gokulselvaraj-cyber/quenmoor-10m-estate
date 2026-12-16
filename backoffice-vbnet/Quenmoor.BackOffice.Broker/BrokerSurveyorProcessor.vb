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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker surveyor record as stored by the back office.</summary>
    Public Class BrokerSurveyorProcessorRow
        Public Property SurveyorNo As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Broker surveyor enriches for sanction screening.
    ''' </summary>
    Public Class BrokerSurveyorProcessor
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
        ''' Broker surveyor flags for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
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
        ''' Broker surveyor approves for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor extracts for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor approves for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker surveyor reports on for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount3(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor reverses for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorNo2(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerSurveyorByBroker(ByVal perilCode As String) As List(Of BrokerSurveyorProcessorRow)
            Dim result As New List(Of BrokerSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, BROKER_REF, GROSS_WEIGHT_KG, RATE_PCT, COUNTRY_CODE FROM dbo.BROKER_SURVEYOR WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker surveyor recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerSurveyorByStatus(ByVal ratePct As Decimal) As List(Of BrokerSurveyorProcessorRow)
            Dim result As New List(Of BrokerSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, BROKER_REF, GROSS_WEIGHT_KG, RATE_PCT, COUNTRY_CODE FROM dbo.BROKER_SURVEYOR WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker surveyor posts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker surveyor extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerSurveyorByKey(ByVal surveyorRef As String) As List(Of BrokerSurveyorProcessorRow)
            Dim result As New List(Of BrokerSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, BROKER_REF, GROSS_WEIGHT_KG, RATE_PCT, COUNTRY_CODE FROM dbo.BROKER_SURVEYOR WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker surveyor enriches for the quarter-end accrual.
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
        ''' Broker surveyor enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorNo3(ByVal rec As BrokerSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker surveyor archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker surveyor archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerSurveyorByKey2(ByVal surveyorRef As String) As List(Of BrokerSurveyorProcessorRow)
            Dim result As New List(Of BrokerSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, BROKER_REF, GROSS_WEIGHT_KG, RATE_PCT, COUNTRY_CODE FROM dbo.BROKER_SURVEYOR WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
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
