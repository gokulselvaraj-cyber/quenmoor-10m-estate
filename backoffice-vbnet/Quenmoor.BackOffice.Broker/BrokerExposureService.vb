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

    ''' <summary>Broker exposure record as stored by the back office.</summary>
    Public Class BrokerExposureServiceRow
        Public Property ExposureNo As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property CancelledFlag As Boolean
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Broker exposure validates for the monthly bordereau.
    ''' </summary>
    Public Class BrokerExposureService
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
        ''' Broker exposure allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerExposureServiceRow) As List(Of String)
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
        ''' Broker exposure reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure recalculates for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerExposureByStatus(ByVal currencyCode As String) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure screens for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge3(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindBrokerExposureByStatus2(ByVal portOfDischarge As String) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure posts when the surveyor report arrives.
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
        ''' Broker exposure reverses for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef3(ByVal rec As BrokerExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker exposure allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerExposureByStatus3(ByVal brokerRef As String) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure validates when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerExposureByPeriod(ByVal ratePct As Decimal) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure enriches for the nightly close.
        ''' </summary>
        Public Function FindBrokerExposureByPeriod2(ByVal grossWeightKg As Decimal) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerExposureByKey(ByVal remarks As String) As List(Of BrokerExposureServiceRow)
            Dim result As New List(Of BrokerExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, BROKER_REF, REMARKS, CANCELLED_FLAG, SURVEYOR_REF FROM dbo.BROKER_EXPOSURE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker exposure approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
