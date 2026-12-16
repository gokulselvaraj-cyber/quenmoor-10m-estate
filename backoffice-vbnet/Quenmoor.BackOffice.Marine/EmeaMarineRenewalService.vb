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

    ''' <summary>Emea marine renewal record as stored by the back office.</summary>
    Public Class EmeaMarineRenewalServiceRow
        Public Property RenewalNo As String
        Public Property MarineRef As String
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property LineCount As Integer
        Public Property RatePct As Decimal
        Public Property TreatyRef As String
        Public Property ReserveAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property SurveyorRef As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea marine renewal re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaMarineRenewalService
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
        ''' Emea marine renewal reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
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
        ''' Emea marine renewal reverses for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal extracts for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal reverses for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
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
        ''' Emea marine renewal enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal allocates for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal allocates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine renewal approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaMarineRenewalOpen(ByVal deductibleAmount As Decimal) As List(Of EmeaMarineRenewalServiceRow)
            Dim result As New List(Of EmeaMarineRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, MARINE_REF, PRIORITY, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_MARINE_RENEWAL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine renewal flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaMarineRenewalByPeriod(ByVal surveyorRef As String) As List(Of EmeaMarineRenewalServiceRow)
            Dim result As New List(Of EmeaMarineRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, MARINE_REF, PRIORITY, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_MARINE_RENEWAL WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine renewal allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine renewal reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaMarineRenewalByBroker(ByVal reserveAmount As Decimal) As List(Of EmeaMarineRenewalServiceRow)
            Dim result As New List(Of EmeaMarineRenewalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, MARINE_REF, PRIORITY, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_MARINE_RENEWAL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineRenewalServiceRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine renewal screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRenewalNo2(ByVal rec As EmeaMarineRenewalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine renewal validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
