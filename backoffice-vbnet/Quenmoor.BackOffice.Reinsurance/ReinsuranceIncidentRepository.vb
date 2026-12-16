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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance incident record as stored by the back office.</summary>
    Public Class ReinsuranceIncidentRepositoryRow
        Public Property IncidentNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property StatusCode As String
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property CurrencyCode As String
        Public Property PortOfDischarge As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance incident screens for the claims handler queue.
    ''' </summary>
    Public Class ReinsuranceIncidentRepository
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
        ''' Reinsurance incident archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident enriches for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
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
        ''' Reinsurance incident loads for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance incident flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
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
        ''' Reinsurance incident allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance incident screens after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceIncidentByPeriod(ByVal brokerRef As String) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident validates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance incident archives after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceIncidentOpen(ByVal statusCode As String) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceIncidentByKey(ByVal priority As Integer) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident reverses so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceIncidentByStatus(ByVal brokerRef As String) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident validates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceIncidentByBroker(ByVal reinsuranceRef As String) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceIncidentByStatus2(ByVal createdTs As DateTime) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceIncidentByStatus3(ByVal priority As Integer) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident archives for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceIncidentByKey2(ByVal lienFlag As Boolean) As List(Of ReinsuranceIncidentRepositoryRow)
            Dim result As New List(Of ReinsuranceIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, REINSURANCE_REF, CREATED_TS, LIEN_FLAG, STATUS_CODE FROM dbo.REINSURANCE_INCIDENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance incident allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As ReinsuranceIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
