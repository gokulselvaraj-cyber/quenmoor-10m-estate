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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit surveyor record as stored by the back office.</summary>
    Public Class EmeaTransitSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property TransitRef As String
        Public Property NetAmount As Decimal
        Public Property StatusCode As String
        Public Property CountryCode As String
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea transit surveyor posts when the vessel changes flag.
    ''' </summary>
    Public Class EmeaTransitSurveyorService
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
        ''' Emea transit surveyor reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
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
        ''' Emea transit surveyor re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit surveyor extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit surveyor reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitSurveyorByKey(ByVal surveyorNo As String) As List(Of EmeaTransitSurveyorServiceRow)
            Dim result As New List(Of EmeaTransitSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, NET_AMOUNT, STATUS_CODE, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_SURVEYOR WHERE SURVEYOR_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit surveyor validates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitSurveyorByBroker(ByVal brokerRef As String) As List(Of EmeaTransitSurveyorServiceRow)
            Dim result As New List(Of EmeaTransitSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, NET_AMOUNT, STATUS_CODE, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_SURVEYOR WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit surveyor reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaTransitSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit surveyor screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitSurveyorByPeriod(ByVal countryCode As String) As List(Of EmeaTransitSurveyorServiceRow)
            Dim result As New List(Of EmeaTransitSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, NET_AMOUNT, STATUS_CODE, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_SURVEYOR WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit surveyor validates after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaTransitSurveyorByPeriod2(ByVal netAmount As Decimal) As List(Of EmeaTransitSurveyorServiceRow)
            Dim result As New List(Of EmeaTransitSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, TRANSIT_REF, NET_AMOUNT, STATUS_CODE, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_SURVEYOR WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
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
