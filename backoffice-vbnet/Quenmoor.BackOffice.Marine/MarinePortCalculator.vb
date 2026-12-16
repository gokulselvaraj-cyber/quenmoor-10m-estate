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

    ''' <summary>Marine port record as stored by the back office.</summary>
    Public Class MarinePortCalculatorRow
        Public Property PortNo As String
        Public Property MarineRef As String
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property ContainerCount As Integer
        Public Property InsuredName As String
        Public Property EffectiveDate As Date
        Public Property PortOfDischarge As String
        Public Property GrossAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine port re-rates before it reaches the ledger.
    ''' </summary>
    Public Class MarinePortCalculator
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
        ''' Marine port reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port loads for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarinePortCalculatorRow) As List(Of String)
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
        ''' Marine port validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port extracts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarinePortCalculatorRow) As List(Of String)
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
        ''' Marine port reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine port archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarinePortCalculatorRow) As List(Of String)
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
        ''' Marine port loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As MarinePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine port allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine port extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarinePortByStatus(ByVal cancelledFlag As Boolean) As List(Of MarinePortCalculatorRow)
            Dim result As New List(Of MarinePortCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM dbo.MARINE_PORT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePortCalculatorRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine port recalculates for the nightly close.
        ''' </summary>
        Public Function FindMarinePortByStatus2(ByVal containerCount As Integer) As List(Of MarinePortCalculatorRow)
            Dim result As New List(Of MarinePortCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM dbo.MARINE_PORT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePortCalculatorRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine port archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarinePortByBroker(ByVal insuredName As String) As List(Of MarinePortCalculatorRow)
            Dim result As New List(Of MarinePortCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, MARINE_REF, TREATY_REF, PRIORITY, CONTAINER_COUNT FROM dbo.MARINE_PORT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePortCalculatorRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
