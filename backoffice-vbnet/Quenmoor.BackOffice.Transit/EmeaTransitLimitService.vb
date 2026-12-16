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

    ''' <summary>Emea transit limit record as stored by the back office.</summary>
    Public Class EmeaTransitLimitServiceRow
        Public Property LimitNo As String
        Public Property TransitRef As String
        Public Property EffectiveDate As Date
        Public Property SurveyorRef As String
        Public Property StatusCode As String
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Emea transit limit screens ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaTransitLimitService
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
        ''' Emea transit limit approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit loads for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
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
        ''' Emea transit limit approves for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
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
        ''' Emea transit limit reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitLimitByBroker(ByVal portOfDischarge As String) As List(Of EmeaTransitLimitServiceRow)
            Dim result As New List(Of EmeaTransitLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, TRANSIT_REF, EFFECTIVE_DATE, SURVEYOR_REF, STATUS_CODE FROM dbo.EMEA_TRANSIT_LIMIT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit limit allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitLimitOpen(ByVal statusCode As String) As List(Of EmeaTransitLimitServiceRow)
            Dim result As New List(Of EmeaTransitLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, TRANSIT_REF, EFFECTIVE_DATE, SURVEYOR_REF, STATUS_CODE FROM dbo.EMEA_TRANSIT_LIMIT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit limit reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit limit screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaTransitLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit limit validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaTransitLimitByPeriod(ByVal effectiveDate As Date) As List(Of EmeaTransitLimitServiceRow)
            Dim result As New List(Of EmeaTransitLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, TRANSIT_REF, EFFECTIVE_DATE, SURVEYOR_REF, STATUS_CODE FROM dbo.EMEA_TRANSIT_LIMIT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit limit reverses for sanction screening.
        ''' </summary>
        Public Function FindEmeaTransitLimitByBroker2(ByVal surveyorRef As String) As List(Of EmeaTransitLimitServiceRow)
            Dim result As New List(Of EmeaTransitLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, TRANSIT_REF, EFFECTIVE_DATE, SURVEYOR_REF, STATUS_CODE FROM dbo.EMEA_TRANSIT_LIMIT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SurveyorRef = rdr.GetString(3)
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
