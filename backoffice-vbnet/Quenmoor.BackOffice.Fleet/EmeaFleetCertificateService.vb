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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Emea fleet certificate record as stored by the back office.</summary>
    Public Class EmeaFleetCertificateServiceRow
        Public Property CertificateNo As String
        Public Property FleetRef As String
        Public Property ContainerCount As Integer
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property RatePct As Decimal
        Public Property PortOfDischarge As String
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Emea fleet certificate posts ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaFleetCertificateService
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
        ''' Emea fleet certificate validates for the nightly close.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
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
        ''' Emea fleet certificate screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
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
        ''' Emea fleet certificate validates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate validates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate validates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaFleetCertificateByPeriod(ByVal cancelledFlag As Boolean) As List(Of EmeaFleetCertificateServiceRow)
            Dim result As New List(Of EmeaFleetCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, CONTAINER_COUNT, INSURED_NAME, STATUS_CODE FROM dbo.EMEA_FLEET_CERTIFICATE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet certificate reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetCertificateByBroker(ByVal approvedFlag As Boolean) As List(Of EmeaFleetCertificateServiceRow)
            Dim result As New List(Of EmeaFleetCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, CONTAINER_COUNT, INSURED_NAME, STATUS_CODE FROM dbo.EMEA_FLEET_CERTIFICATE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet certificate archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetCertificateOpen(ByVal ratePct As Decimal) As List(Of EmeaFleetCertificateServiceRow)
            Dim result As New List(Of EmeaFleetCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, CONTAINER_COUNT, INSURED_NAME, STATUS_CODE FROM dbo.EMEA_FLEET_CERTIFICATE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet certificate screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet certificate archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet certificate screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet certificate archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaFleetCertificateByBroker2(ByVal createdTs As DateTime) As List(Of EmeaFleetCertificateServiceRow)
            Dim result As New List(Of EmeaFleetCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, CONTAINER_COUNT, INSURED_NAME, STATUS_CODE FROM dbo.EMEA_FLEET_CERTIFICATE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet certificate validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaFleetCertificateByStatus(ByVal fleetRef As String) As List(Of EmeaFleetCertificateServiceRow)
            Dim result As New List(Of EmeaFleetCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, CONTAINER_COUNT, INSURED_NAME, STATUS_CODE FROM dbo.EMEA_FLEET_CERTIFICATE WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet certificate approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaFleetCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
