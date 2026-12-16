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

    ''' <summary>Emea fleet port record as stored by the back office.</summary>
    Public Class EmeaFleetPortServiceRow
        Public Property PortNo As String
        Public Property FleetRef As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property LineCount As Integer
        Public Property PortOfDischarge As String
        Public Property Quantity As Integer
        Public Property VesselName As String
        Public Property SurveyorRef As String
        Public Property ContactEmail As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Emea fleet port flags when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaFleetPortService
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
        ''' Emea fleet port flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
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
        ''' Emea fleet port loads for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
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
        ''' Emea fleet port loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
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
        ''' Emea fleet port recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port screens for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet port screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaFleetPortByKey(ByVal contactEmail As String) As List(Of EmeaFleetPortServiceRow)
            Dim result As New List(Of EmeaFleetPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, GROSS_AMOUNT, APPROVED_FLAG, NET_AMOUNT FROM dbo.EMEA_FLEET_PORT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet port allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet port loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet port reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetPortByStatus(ByVal netAmount As Decimal) As List(Of EmeaFleetPortServiceRow)
            Dim result As New List(Of EmeaFleetPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, GROSS_AMOUNT, APPROVED_FLAG, NET_AMOUNT FROM dbo.EMEA_FLEET_PORT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet port extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetPortByPeriod(ByVal portNo As String) As List(Of EmeaFleetPortServiceRow)
            Dim result As New List(Of EmeaFleetPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, GROSS_AMOUNT, APPROVED_FLAG, NET_AMOUNT FROM dbo.EMEA_FLEET_PORT WHERE PORT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet port recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaFleetPortByPeriod2(ByVal approvedFlag As Boolean) As List(Of EmeaFleetPortServiceRow)
            Dim result As New List(Of EmeaFleetPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, GROSS_AMOUNT, APPROVED_FLAG, NET_AMOUNT FROM dbo.EMEA_FLEET_PORT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet port reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetPortByKey2(ByVal grossAmount As Decimal) As List(Of EmeaFleetPortServiceRow)
            Dim result As New List(Of EmeaFleetPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, FLEET_REF, GROSS_AMOUNT, APPROVED_FLAG, NET_AMOUNT FROM dbo.EMEA_FLEET_PORT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet port recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaFleetPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
