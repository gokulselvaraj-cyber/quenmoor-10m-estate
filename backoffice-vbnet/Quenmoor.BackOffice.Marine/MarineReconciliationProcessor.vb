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

    ''' <summary>Marine reconciliation record as stored by the back office.</summary>
    Public Class MarineReconciliationProcessorRow
        Public Property ReconciliationNo As String
        Public Property MarineRef As String
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property EffectiveDate As Date
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property VesselName As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Marine reconciliation loads for sanction screening.
    ''' </summary>
    Public Class MarineReconciliationProcessor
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
        ''' Marine reconciliation recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation screens for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation screens when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine reconciliation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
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
        ''' Marine reconciliation reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As MarineReconciliationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation screens before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineReconciliationOpen(ByVal sumInsured As Decimal) As List(Of MarineReconciliationProcessorRow)
            Dim result As New List(Of MarineReconciliationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationProcessorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine reconciliation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineReconciliationOpen2(ByVal expiryDate As Date) As List(Of MarineReconciliationProcessorRow)
            Dim result As New List(Of MarineReconciliationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationProcessorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine reconciliation posts for sanction screening.
        ''' </summary>
        Public Function FindMarineReconciliationByKey(ByVal effectiveDate As Date) As List(Of MarineReconciliationProcessorRow)
            Dim result As New List(Of MarineReconciliationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationProcessorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine reconciliation approves so finance can reconcile.
        ''' </summary>
        Public Function FindMarineReconciliationByPeriod(ByVal reconciliationNo As String) As List(Of MarineReconciliationProcessorRow)
            Dim result As New List(Of MarineReconciliationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationProcessorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine reconciliation archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine reconciliation extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine reconciliation recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineReconciliationOpen3(ByVal lineCount As Integer) As List(Of MarineReconciliationProcessorRow)
            Dim result As New List(Of MarineReconciliationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationProcessorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
