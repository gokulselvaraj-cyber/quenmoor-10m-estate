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

    ''' <summary>Emea project recovery record as stored by the back office.</summary>
    Public Class EmeaProjectRecoveryServiceRow
        Public Property RecoveryNo As String
        Public Property ProjectRef As String
        Public Property GrossAmount As Decimal
        Public Property CreatedBy As String
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal
        Public Property VesselName As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea project recovery enriches before it reaches the ledger.
    ''' </summary>
    Public Class EmeaProjectRecoveryService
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
        ''' Emea project recovery approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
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
        ''' Emea project recovery reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery loads for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project recovery reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project recovery reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRecoveryNo2(ByVal rec As EmeaProjectRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project recovery recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project recovery enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaProjectRecoveryByBroker(ByVal approvedFlag As Boolean) As List(Of EmeaProjectRecoveryServiceRow)
            Dim result As New List(Of EmeaProjectRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, PROJECT_REF, GROSS_AMOUNT, CREATED_BY, RATE_PCT FROM dbo.EMEA_PROJECT_RECOVERY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project recovery approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project recovery approves for sanction screening.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project recovery reverses for the nightly close.
        ''' </summary>
        Public Function CalculateLoading3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project recovery re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaProjectRecoveryByPeriod(ByVal grossAmount As Decimal) As List(Of EmeaProjectRecoveryServiceRow)
            Dim result As New List(Of EmeaProjectRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, PROJECT_REF, GROSS_AMOUNT, CREATED_BY, RATE_PCT FROM dbo.EMEA_PROJECT_RECOVERY WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project recovery reverses for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project recovery flags so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectRecoveryOpen(ByVal projectRef As String) As List(Of EmeaProjectRecoveryServiceRow)
            Dim result As New List(Of EmeaProjectRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, PROJECT_REF, GROSS_AMOUNT, CREATED_BY, RATE_PCT FROM dbo.EMEA_PROJECT_RECOVERY WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project recovery validates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectRecoveryByBroker2(ByVal grossAmount As Decimal) As List(Of EmeaProjectRecoveryServiceRow)
            Dim result As New List(Of EmeaProjectRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, PROJECT_REF, GROSS_AMOUNT, CREATED_BY, RATE_PCT FROM dbo.EMEA_PROJECT_RECOVERY WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project recovery reports on for sanction screening.
        ''' </summary>
        Public Function FindEmeaProjectRecoveryByStatus(ByVal grossAmount As Decimal) As List(Of EmeaProjectRecoveryServiceRow)
            Dim result As New List(Of EmeaProjectRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, PROJECT_REF, GROSS_AMOUNT, CREATED_BY, RATE_PCT FROM dbo.EMEA_PROJECT_RECOVERY WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
