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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit lineslip record as stored by the back office.</summary>
    Public Class EmeaTransitLineslipServiceRow
        Public Property LineslipNo As String
        Public Property TransitRef As String
        Public Property ReserveAmount As Decimal
        Public Property VoyageRef As String
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property VesselName As String
        Public Property TreatyRef As String
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea transit lineslip allocates when the vessel changes flag.
    ''' </summary>
    Public Class EmeaTransitLineslipService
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
        ''' Emea transit lineslip validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitLineslipOpen(ByVal statusCode As String) As List(Of EmeaTransitLineslipServiceRow)
            Dim result As New List(Of EmeaTransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, RESERVE_AMOUNT, VOYAGE_REF, PORT_OF_DISCHARGE FROM dbo.EMEA_TRANSIT_LINESLIP WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit lineslip reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineslipNo2(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit lineslip extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitLineslipByStatus(ByVal voyageRef As String) As List(Of EmeaTransitLineslipServiceRow)
            Dim result As New List(Of EmeaTransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, RESERVE_AMOUNT, VOYAGE_REF, PORT_OF_DISCHARGE FROM dbo.EMEA_TRANSIT_LINESLIP WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit lineslip extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As EmeaTransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit lineslip reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaTransitLineslipOpen2(ByVal surveyorRef As String) As List(Of EmeaTransitLineslipServiceRow)
            Dim result As New List(Of EmeaTransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, RESERVE_AMOUNT, VOYAGE_REF, PORT_OF_DISCHARGE FROM dbo.EMEA_TRANSIT_LINESLIP WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit lineslip reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit lineslip flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitLineslipByBroker(ByVal vesselName As String) As List(Of EmeaTransitLineslipServiceRow)
            Dim result As New List(Of EmeaTransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, RESERVE_AMOUNT, VOYAGE_REF, PORT_OF_DISCHARGE FROM dbo.EMEA_TRANSIT_LINESLIP WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
