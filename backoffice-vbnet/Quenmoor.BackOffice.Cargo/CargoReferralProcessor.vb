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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo referral record as stored by the back office.</summary>
    Public Class CargoReferralProcessorRow
        Public Property ReferralNo As String
        Public Property CargoRef As String
        Public Property Priority As Integer
        Public Property Remarks As String
        Public Property UpdatedTs As DateTime
        Public Property InsuredName As String
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property BrokerRef As String
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Cargo referral reconciles after the broker amends the slip.
    ''' </summary>
    Public Class CargoReferralProcessor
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
        ''' Cargo referral archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral validates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral allocates for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoReferralProcessorRow) As List(Of String)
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
        ''' Cargo referral reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoReferralProcessorRow) As List(Of String)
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
        ''' Cargo referral posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo referral extracts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo referral validates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoReferralByBroker(ByVal cargoRef As String) As List(Of CargoReferralProcessorRow)
            Dim result As New List(Of CargoReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, PRIORITY, REMARKS, UPDATED_TS FROM dbo.CARGO_REFERRAL WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo referral reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateCargoRef2(ByVal rec As CargoReferralProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo referral screens for sanction screening.
        ''' </summary>
        Public Function FindCargoReferralByStatus(ByVal insuredName As String) As List(Of CargoReferralProcessorRow)
            Dim result As New List(Of CargoReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, PRIORITY, REMARKS, UPDATED_TS FROM dbo.CARGO_REFERRAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo referral validates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoReferralByBroker2(ByVal approvedFlag As Boolean) As List(Of CargoReferralProcessorRow)
            Dim result As New List(Of CargoReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, PRIORITY, REMARKS, UPDATED_TS FROM dbo.CARGO_REFERRAL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo referral reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoReferralByStatus2(ByVal referralNo As String) As List(Of CargoReferralProcessorRow)
            Dim result As New List(Of CargoReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, PRIORITY, REMARKS, UPDATED_TS FROM dbo.CARGO_REFERRAL WHERE REFERRAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", referralNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo referral re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo referral reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo referral approves for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoReferralByPeriod(ByVal ratePct As Decimal) As List(Of CargoReferralProcessorRow)
            Dim result As New List(Of CargoReferralProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, PRIORITY, REMARKS, UPDATED_TS FROM dbo.CARGO_REFERRAL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoReferralProcessorRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
