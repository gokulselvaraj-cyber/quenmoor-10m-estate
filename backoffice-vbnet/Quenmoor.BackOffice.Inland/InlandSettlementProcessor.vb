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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland settlement record as stored by the back office.</summary>
    Public Class InlandSettlementProcessorRow
        Public Property SettlementNo As String
        Public Property InlandRef As String
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property Priority As Integer
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Inland settlement archives for the claims handler queue.
    ''' </summary>
    Public Class InlandSettlementProcessor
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
        ''' Inland settlement reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement screens for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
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
        ''' Inland settlement allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement allocates so finance can reconcile.
        ''' </summary>
        Public Function FindInlandSettlementByKey(ByVal priority As Integer) As List(Of InlandSettlementProcessorRow)
            Dim result As New List(Of InlandSettlementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM dbo.INLAND_SETTLEMENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSettlementProcessorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland settlement reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandSettlementByPeriod(ByVal effectiveDate As Date) As List(Of InlandSettlementProcessorRow)
            Dim result As New List(Of InlandSettlementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM dbo.INLAND_SETTLEMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSettlementProcessorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland settlement allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As InlandSettlementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland settlement flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandSettlementOpen(ByVal lienFlag As Boolean) As List(Of InlandSettlementProcessorRow)
            Dim result As New List(Of InlandSettlementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM dbo.INLAND_SETTLEMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSettlementProcessorRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland settlement validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
