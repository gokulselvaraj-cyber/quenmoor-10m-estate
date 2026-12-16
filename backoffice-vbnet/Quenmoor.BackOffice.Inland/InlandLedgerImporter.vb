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

    ''' <summary>Inland ledger record as stored by the back office.</summary>
    Public Class InlandLedgerImporterRow
        Public Property LedgerNo As String
        Public Property InlandRef As String
        Public Property CountryCode As String
        Public Property VesselName As String
        Public Property CancelledFlag As Boolean
        Public Property VoyageRef As String
        Public Property InsuredName As String
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Inland ledger reconciles for the nightly close.
    ''' </summary>
    Public Class InlandLedgerImporter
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
        ''' Inland ledger allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger recalculates for sanction screening.
        ''' </summary>
        Public Function FindInlandLedgerByStatus(ByVal voyageRef As String) As List(Of InlandLedgerImporterRow)
            Dim result As New List(Of InlandLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME, CANCELLED_FLAG FROM dbo.INLAND_LEDGER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland ledger approves for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland ledger re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandLedgerByBroker(ByVal insuredName As String) As List(Of InlandLedgerImporterRow)
            Dim result As New List(Of InlandLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME, CANCELLED_FLAG FROM dbo.INLAND_LEDGER WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland ledger reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland ledger reconciles before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland ledger reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandLedgerByStatus2(ByVal containerCount As Integer) As List(Of InlandLedgerImporterRow)
            Dim result As New List(Of InlandLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME, CANCELLED_FLAG FROM dbo.INLAND_LEDGER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland ledger reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger loads for sanction screening.
        ''' </summary>
        Public Function FindInlandLedgerByPeriod(ByVal inlandRef As String) As List(Of InlandLedgerImporterRow)
            Dim result As New List(Of InlandLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME, CANCELLED_FLAG FROM dbo.INLAND_LEDGER WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland ledger loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As InlandLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland ledger screens for the claims handler queue.
        ''' </summary>
        Public Function FindInlandLedgerByStatus3(ByVal perilCode As String) As List(Of InlandLedgerImporterRow)
            Dim result As New List(Of InlandLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, INLAND_REF, COUNTRY_CODE, VESSEL_NAME, CANCELLED_FLAG FROM dbo.INLAND_LEDGER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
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
