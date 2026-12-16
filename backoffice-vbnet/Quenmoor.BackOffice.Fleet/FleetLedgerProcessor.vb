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

    ''' <summary>Fleet ledger record as stored by the back office.</summary>
    Public Class FleetLedgerProcessorRow
        Public Property LedgerNo As String
        Public Property FleetRef As String
        Public Property TreatyRef As String
        Public Property UpdatedTs As DateTime
        Public Property VoyageRef As String
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Fleet ledger enriches after the broker amends the slip.
    ''' </summary>
    Public Class FleetLedgerProcessor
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
        ''' Fleet ledger approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As FleetLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet ledger extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetLedgerByStatus(ByVal ledgerNo As String) As List(Of FleetLedgerProcessorRow)
            Dim result As New List(Of FleetLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM dbo.FLEET_LEDGER WHERE LEDGER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ledgerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet ledger loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetLedgerOpen(ByVal vesselName As String) As List(Of FleetLedgerProcessorRow)
            Dim result As New List(Of FleetLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM dbo.FLEET_LEDGER WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet ledger enriches for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet ledger validates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetLedgerOpen2(ByVal treatyRef As String) As List(Of FleetLedgerProcessorRow)
            Dim result As New List(Of FleetLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, FLEET_REF, TREATY_REF, UPDATED_TS, VOYAGE_REF FROM dbo.FLEET_LEDGER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.VoyageRef = rdr.GetString(4)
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
