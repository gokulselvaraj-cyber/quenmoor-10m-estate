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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability journal record as stored by the back office.</summary>
    Public Class LiabilityJournalProcessorRow
        Public Property JournalNo As String
        Public Property LiabilityRef As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property NetAmount As Decimal
        Public Property ContactEmail As String
        Public Property CancelledFlag As Boolean
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability journal recalculates for the claims handler queue.
    ''' </summary>
    Public Class LiabilityJournalProcessor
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
        ''' Liability journal archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal archives for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal reconciles when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability journal flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability journal flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability journal reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Liability journal approves for sanction screening.
        ''' </summary>
        Public Function FindLiabilityJournalByStatus(ByVal netAmount As Decimal) As List(Of LiabilityJournalProcessorRow)
            Dim result As New List(Of LiabilityJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM dbo.LIABILITY_JOURNAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityJournalProcessorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability journal approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityJournalByPeriod(ByVal contactEmail As String) As List(Of LiabilityJournalProcessorRow)
            Dim result As New List(Of LiabilityJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM dbo.LIABILITY_JOURNAL WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityJournalProcessorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability journal reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability journal screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As LiabilityJournalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability journal flags ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability journal recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityJournalOpen(ByVal netAmount As Decimal) As List(Of LiabilityJournalProcessorRow)
            Dim result As New List(Of LiabilityJournalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, LIABILITY_REF, EXPIRY_DATE, VESSEL_NAME, NET_AMOUNT FROM dbo.LIABILITY_JOURNAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityJournalProcessorRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
