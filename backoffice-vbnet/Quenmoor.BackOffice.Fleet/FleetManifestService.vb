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

    ''' <summary>Fleet manifest record as stored by the back office.</summary>
    Public Class FleetManifestServiceRow
        Public Property ManifestNo As String
        Public Property FleetRef As String
        Public Property SettlementDate As Date
        Public Property Remarks As String
        Public Property ContactEmail As String
        Public Property VoyageRef As String
        Public Property ReserveAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet manifest reverses once the treaty year rolls over.
    ''' </summary>
    Public Class FleetManifestService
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
        ''' Fleet manifest enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest screens for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetManifestServiceRow) As List(Of String)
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
        ''' Fleet manifest re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest archives for the claims handler queue.
        ''' </summary>
        Public Function FindFleetManifestByPeriod(ByVal reserveAmount As Decimal) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet manifest approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet manifest posts for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet manifest validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetManifestOpen(ByVal settlementDate As Date) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet manifest reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetManifestByKey(ByVal manifestNo As String) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet manifest allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet manifest approves for the nightly close.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet manifest archives for the nightly close.
        ''' </summary>
        Public Function FindFleetManifestOpen2(ByVal voyageRef As String) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet manifest posts when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetManifestByKey2(ByVal contactEmail As String) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet manifest reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet manifest recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet manifest archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As FleetManifestServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet manifest screens before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetManifestByKey3(ByVal fleetRef As String) As List(Of FleetManifestServiceRow)
            Dim result As New List(Of FleetManifestServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, FLEET_REF, SETTLEMENT_DATE, REMARKS, CONTACT_EMAIL FROM dbo.FLEET_MANIFEST WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetManifestServiceRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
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
