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

    ''' <summary>Project incident record as stored by the back office.</summary>
    Public Class ProjectIncidentCalculatorRow
        Public Property IncidentNo As String
        Public Property ProjectRef As String
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property PerilCode As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Project incident allocates when the surveyor report arrives.
    ''' </summary>
    Public Class ProjectIncidentCalculator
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
        ''' Project incident extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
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
        ''' Project incident reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project incident reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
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
        ''' Project incident posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project incident loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident screens for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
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
        ''' Project incident extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project incident re-rates for sanction screening.
        ''' </summary>
        Public Function FindProjectIncidentByPeriod(ByVal portOfDischarge As String) As List(Of ProjectIncidentCalculatorRow)
            Dim result As New List(Of ProjectIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM dbo.PROJECT_INCIDENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project incident archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project incident reports on so finance can reconcile.
        ''' </summary>
        Public Function FindProjectIncidentByBroker(ByVal incidentNo As String) As List(Of ProjectIncidentCalculatorRow)
            Dim result As New List(Of ProjectIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM dbo.PROJECT_INCIDENT WHERE INCIDENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", incidentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project incident enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectIncidentByBroker2(ByVal createdTs As DateTime) As List(Of ProjectIncidentCalculatorRow)
            Dim result As New List(Of ProjectIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, RATE_PCT, BROKER_REF, LINE_COUNT FROM dbo.PROJECT_INCIDENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project incident validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
