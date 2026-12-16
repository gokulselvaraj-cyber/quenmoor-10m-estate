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

    ''' <summary>Emea hull exclusion record as stored by the back office.</summary>
    Public Class EmeaHullExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property HullRef As String
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property VesselName As String
        Public Property LineCount As Integer
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea hull exclusion reverses when the vessel changes flag.
    ''' </summary>
    Public Class EmeaHullExclusionService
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
        ''' Emea hull exclusion allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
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
        ''' Emea hull exclusion enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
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
        ''' Emea hull exclusion archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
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
        ''' Emea hull exclusion archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion loads for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullExclusionByStatus(ByVal vesselName As String) As List(Of EmeaHullExclusionServiceRow)
            Dim result As New List(Of EmeaHullExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, PORT_OF_DISCHARGE, VOYAGE_REF, VESSEL_NAME FROM dbo.EMEA_HULL_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull exclusion reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaHullExclusionByKey(ByVal ratePct As Decimal) As List(Of EmeaHullExclusionServiceRow)
            Dim result As New List(Of EmeaHullExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, PORT_OF_DISCHARGE, VOYAGE_REF, VESSEL_NAME FROM dbo.EMEA_HULL_EXCLUSION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull exclusion enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaHullExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull exclusion extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaHullExclusionByKey2(ByVal vesselName As String) As List(Of EmeaHullExclusionServiceRow)
            Dim result As New List(Of EmeaHullExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, PORT_OF_DISCHARGE, VOYAGE_REF, VESSEL_NAME FROM dbo.EMEA_HULL_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull exclusion enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull exclusion allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaHullExclusionByBroker(ByVal updatedTs As DateTime) As List(Of EmeaHullExclusionServiceRow)
            Dim result As New List(Of EmeaHullExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, HULL_REF, PORT_OF_DISCHARGE, VOYAGE_REF, VESSEL_NAME FROM dbo.EMEA_HULL_EXCLUSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull exclusion recalculates for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
