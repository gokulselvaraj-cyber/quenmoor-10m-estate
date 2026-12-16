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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull reserve record as stored by the back office.</summary>
    Public Class HullReserveCalculatorRow
        Public Property ReserveNo As String
        Public Property HullRef As String
        Public Property TreatyRef As String
        Public Property PortOfDischarge As String
        Public Property VesselName As String
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Hull reserve enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class HullReserveCalculator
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
        ''' Hull reserve enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve validates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullReserveCalculatorRow) As List(Of String)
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
        ''' Hull reserve loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullReserveCalculatorRow) As List(Of String)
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
        ''' Hull reserve extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reserve allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullReserveOpen(ByVal vesselName As String) As List(Of HullReserveCalculatorRow)
            Dim result As New List(Of HullReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.HULL_RESERVE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull reserve approves for sanction screening.
        ''' </summary>
        Public Function FindHullReserveOpen2(ByVal remarks As String) As List(Of HullReserveCalculatorRow)
            Dim result As New List(Of HullReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.HULL_RESERVE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull reserve loads for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull reserve approves for the claims handler queue.
        ''' </summary>
        Public Function FindHullReserveOpen3(ByVal treatyRef As String) As List(Of HullReserveCalculatorRow)
            Dim result As New List(Of HullReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM dbo.HULL_RESERVE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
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
