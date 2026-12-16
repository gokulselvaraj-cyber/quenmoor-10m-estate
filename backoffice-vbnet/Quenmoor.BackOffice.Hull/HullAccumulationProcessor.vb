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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull accumulation record as stored by the back office.</summary>
    Public Class HullAccumulationProcessorRow
        Public Property AccumulationNo As String
        Public Property HullRef As String
        Public Property InsuredName As String
        Public Property VesselName As String
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property ExpiryDate As Date
        Public Property Remarks As String
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Hull accumulation validates when the surveyor report arrives.
    ''' </summary>
    Public Class HullAccumulationProcessor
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
        ''' Hull accumulation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation screens for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation archives for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullAccumulationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull accumulation screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullAccumulationByPeriod(ByVal hullRef As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull accumulation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullAccumulationByPeriod2(ByVal accumulationNo As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE ACCUMULATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", accumulationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullAccumulationByKey(ByVal expiryDate As Date) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull accumulation extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullAccumulationByKey2(ByVal vesselName As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation reports on for the nightly close.
        ''' </summary>
        Public Function FindHullAccumulationByKey3(ByVal vesselName As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation validates for sanction screening.
        ''' </summary>
        Public Function FindHullAccumulationByPeriod3(ByVal hullRef As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull accumulation re-rates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull accumulation reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Hull accumulation validates when the vessel changes flag.
        ''' </summary>
        Public Function FindHullAccumulationOpen(ByVal vesselName As String) As List(Of HullAccumulationProcessorRow)
            Dim result As New List(Of HullAccumulationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, HULL_REF, INSURED_NAME, VESSEL_NAME, PORT_OF_DISCHARGE FROM dbo.HULL_ACCUMULATION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullAccumulationProcessorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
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
