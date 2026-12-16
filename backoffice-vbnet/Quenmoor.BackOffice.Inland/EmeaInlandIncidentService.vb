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

    ''' <summary>Emea inland incident record as stored by the back office.</summary>
    Public Class EmeaInlandIncidentServiceRow
        Public Property IncidentNo As String
        Public Property InlandRef As String
        Public Property RatePct As Decimal
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String
        Public Property PortOfDischarge As String
        Public Property ContactEmail As String
        Public Property VesselName As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea inland incident flags so finance can reconcile.
    ''' </summary>
    Public Class EmeaInlandIncidentService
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
        ''' Emea inland incident flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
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
        ''' Emea inland incident reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland incident reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaInlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland incident flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaInlandIncidentByStatus(ByVal createdTs As DateTime) As List(Of EmeaInlandIncidentServiceRow)
            Dim result As New List(Of EmeaInlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, RATE_PCT, CONTAINER_COUNT, STATUS_CODE FROM dbo.EMEA_INLAND_INCIDENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland incident re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaInlandIncidentByKey(ByVal vesselName As String) As List(Of EmeaInlandIncidentServiceRow)
            Dim result As New List(Of EmeaInlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, RATE_PCT, CONTAINER_COUNT, STATUS_CODE FROM dbo.EMEA_INLAND_INCIDENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland incident recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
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
