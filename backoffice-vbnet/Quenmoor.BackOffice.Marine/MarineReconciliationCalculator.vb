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
    Public Class MarineReconciliationCalculatorRow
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
    ''' Marine reconciliation recalculates so finance can reconcile.
    ''' </summary>
    Public Class MarineReconciliationCalculator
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
        ''' Marine reconciliation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation validates for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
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
        ''' Marine reconciliation screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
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
        ''' Marine reconciliation flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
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
        ''' Marine reconciliation extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineReconciliationOpen(ByVal createdTs As DateTime) As List(Of MarineReconciliationCalculatorRow)
            Dim result As New List(Of MarineReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationCalculatorRow()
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
        ''' Marine reconciliation allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineReconciliationOpen2(ByVal createdTs As DateTime) As List(Of MarineReconciliationCalculatorRow)
            Dim result As New List(Of MarineReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationCalculatorRow()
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
        ''' Marine reconciliation screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine reconciliation reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineReconciliationByBroker(ByVal sumInsured As Decimal) As List(Of MarineReconciliationCalculatorRow)
            Dim result As New List(Of MarineReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationCalculatorRow()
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
        ''' Marine reconciliation loads for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindMarineReconciliationOpen3(ByVal expiryDate As Date) As List(Of MarineReconciliationCalculatorRow)
            Dim result As New List(Of MarineReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationCalculatorRow()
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
        ''' Marine reconciliation allocates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine reconciliation posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineReconciliationByPeriod(ByVal expiryDate As Date) As List(Of MarineReconciliationCalculatorRow)
            Dim result As New List(Of MarineReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, MARINE_REF, LINE_COUNT, VOYAGE_REF, EFFECTIVE_DATE FROM dbo.MARINE_RECONCILIATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineReconciliationCalculatorRow()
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
        ''' Marine reconciliation recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine reconciliation archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As MarineReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
