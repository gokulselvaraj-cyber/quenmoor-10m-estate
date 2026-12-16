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

    ''' <summary>Liability recovery record as stored by the back office.</summary>
    Public Class LiabilityRecoveryRepositoryRow
        Public Property RecoveryNo As String
        Public Property LiabilityRef As String
        Public Property PortOfLoading As String
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property CreatedBy As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Liability recovery enriches for the nightly close.
    ''' </summary>
    Public Class LiabilityRecoveryRepository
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
        ''' Liability recovery validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery posts for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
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
        ''' Liability recovery approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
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
        ''' Liability recovery enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability recovery flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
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
        ''' Liability recovery reports on for the nightly close.
        ''' </summary>
        Public Function FindLiabilityRecoveryByPeriod(ByVal recoveryNo As String) As List(Of LiabilityRecoveryRepositoryRow)
            Dim result As New List(Of LiabilityRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM dbo.LIABILITY_RECOVERY WHERE RECOVERY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", recoveryNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability recovery enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityRecoveryByPeriod2(ByVal approvedFlag As Boolean) As List(Of LiabilityRecoveryRepositoryRow)
            Dim result As New List(Of LiabilityRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM dbo.LIABILITY_RECOVERY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability recovery recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityRecoveryOpen(ByVal liabilityRef As String) As List(Of LiabilityRecoveryRepositoryRow)
            Dim result As New List(Of LiabilityRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM dbo.LIABILITY_RECOVERY WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability recovery recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityRecoveryByBroker(ByVal effectiveDate As Date) As List(Of LiabilityRecoveryRepositoryRow)
            Dim result As New List(Of LiabilityRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM dbo.LIABILITY_RECOVERY WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability recovery validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityRecoveryOpen2(ByVal updatedTs As DateTime) As List(Of LiabilityRecoveryRepositoryRow)
            Dim result As New List(Of LiabilityRecoveryRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, LIABILITY_REF, PORT_OF_LOADING, EFFECTIVE_DATE, UPDATED_TS FROM dbo.LIABILITY_RECOVERY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRecoveryRepositoryRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability recovery screens for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability recovery allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As LiabilityRecoveryRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
