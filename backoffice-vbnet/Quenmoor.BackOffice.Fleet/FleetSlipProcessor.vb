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

    ''' <summary>Fleet slip record as stored by the back office.</summary>
    Public Class FleetSlipProcessorRow
        Public Property SlipNo As String
        Public Property FleetRef As String
        Public Property VoyageRef As String
        Public Property RatePct As Decimal
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer
        Public Property ContactEmail As String
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Fleet slip loads for the claims handler queue.
    ''' </summary>
    Public Class FleetSlipProcessor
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
        ''' Fleet slip posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip flags for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetSlipProcessorRow) As List(Of String)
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
        ''' Fleet slip flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetSlipProcessorRow) As List(Of String)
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
        ''' Fleet slip flags for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetSlipProcessorRow) As List(Of String)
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
        ''' Fleet slip flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet slip allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef3(ByVal rec As FleetSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet slip re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetSlipByBroker(ByVal lineCount As Integer) As List(Of FleetSlipProcessorRow)
            Dim result As New List(Of FleetSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM dbo.FLEET_SLIP WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet slip flags for the nightly close.
        ''' </summary>
        Public Function FindFleetSlipByStatus(ByVal fleetRef As String) As List(Of FleetSlipProcessorRow)
            Dim result As New List(Of FleetSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM dbo.FLEET_SLIP WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet slip approves when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetSlipOpen(ByVal contactEmail As String) As List(Of FleetSlipProcessorRow)
            Dim result As New List(Of FleetSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, FLEET_REF, VOYAGE_REF, RATE_PCT, LINE_COUNT FROM dbo.FLEET_SLIP WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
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
