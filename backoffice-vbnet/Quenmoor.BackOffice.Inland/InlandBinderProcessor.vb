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

    ''' <summary>Inland binder record as stored by the back office.</summary>
    Public Class InlandBinderProcessorRow
        Public Property BinderNo As String
        Public Property InlandRef As String
        Public Property VesselName As String
        Public Property Priority As Integer
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String
        Public Property NetAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Inland binder reconciles before it reaches the ledger.
    ''' </summary>
    Public Class InlandBinderProcessor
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
        ''' Inland binder screens for the nightly close.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandBinderProcessorRow) As List(Of String)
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
        ''' Inland binder archives so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder allocates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandBinderProcessorRow) As List(Of String)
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
        ''' Inland binder flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandBinderProcessorRow) As List(Of String)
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
        ''' Inland binder reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As InlandBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland binder approves for the claims handler queue.
        ''' </summary>
        Public Function FindInlandBinderByPeriod(ByVal deductibleAmount As Decimal) As List(Of InlandBinderProcessorRow)
            Dim result As New List(Of InlandBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM dbo.INLAND_BINDER WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland binder flags for sanction screening.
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
        ''' Inland binder reconciles for sanction screening.
        ''' </summary>
        Public Function FindInlandBinderByBroker(ByVal approvedFlag As Boolean) As List(Of InlandBinderProcessorRow)
            Dim result As New List(Of InlandBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM dbo.INLAND_BINDER WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland binder allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandBinderOpen(ByVal inlandRef As String) As List(Of InlandBinderProcessorRow)
            Dim result As New List(Of InlandBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM dbo.INLAND_BINDER WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland binder flags so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland binder enriches for the quarter-end accrual.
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
        ''' Inland binder reverses for sanction screening.
        ''' </summary>
        Public Function FindInlandBinderByPeriod2(ByVal netAmount As Decimal) As List(Of InlandBinderProcessorRow)
            Dim result As New List(Of InlandBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM dbo.INLAND_BINDER WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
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
