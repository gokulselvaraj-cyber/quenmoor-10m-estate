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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo incident record as stored by the back office.</summary>
    Public Class CargoIncidentProcessorRow
        Public Property IncidentNo As String
        Public Property CargoRef As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ContactEmail As String
        Public Property InsuredName As String
        Public Property BrokerRef As String
        Public Property TreatyRef As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Cargo incident flags for the monthly bordereau.
    ''' </summary>
    Public Class CargoIncidentProcessor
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
        ''' Cargo incident screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident reverses for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoIncidentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo incident enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoIncidentOpen(ByVal brokerRef As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindCargoIncidentOpen2(ByVal contactEmail As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Cargo incident extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoIncidentByPeriod(ByVal brokerRef As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident flags so finance can reconcile.
        ''' </summary>
        Public Function FindCargoIncidentByPeriod2(ByVal cargoRef As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident reconciles before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo incident posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoIncidentByStatus(ByVal incidentNo As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE INCIDENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", incidentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoIncidentByStatus2(ByVal voyageRef As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo incident approves for the claims handler queue.
        ''' </summary>
        Public Function FindCargoIncidentByStatus3(ByVal cargoRef As String) As List(Of CargoIncidentProcessorRow)
            Dim result As New List(Of CargoIncidentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.CARGO_INCIDENT WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoIncidentProcessorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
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
