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

    ''' <summary>Cargo journal record as stored by the back office.</summary>
    Public Class CargoJournalImporterRow
        Public Property JournalNo As String
        Public Property CargoRef As String
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property CancelledFlag As Boolean
        Public Property CargoClass As String
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Cargo journal screens when the vessel changes flag.
    ''' </summary>
    Public Class CargoJournalImporter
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
        ''' Cargo journal recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoJournalImporterRow) As List(Of String)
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
        ''' Cargo journal reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal posts for the claims handler queue.
        ''' </summary>
        Public Function FindCargoJournalOpen(ByVal cancelledFlag As Boolean) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoJournalByKey(ByVal vesselName As String) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoJournalOpen2(ByVal journalNo As String) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE JOURNAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", journalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoJournalByKey2(ByVal netAmount As Decimal) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoJournalByBroker(ByVal treatyRef As String) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoJournalByPeriod(ByVal vesselName As String) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo journal reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef3(ByVal rec As CargoJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo journal reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoJournalByStatus(ByVal journalNo As String) As List(Of CargoJournalImporterRow)
            Dim result As New List(Of CargoJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, CARGO_REF, VESSEL_NAME, TREATY_REF, CANCELLED_FLAG FROM dbo.CARGO_JOURNAL WHERE JOURNAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", journalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
