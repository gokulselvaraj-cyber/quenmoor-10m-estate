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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability incident record as stored by the back office.</summary>
    Public Class EmeaLiabilityIncidentServiceRow
        Public Property IncidentNo As String
        Public Property LiabilityRef As String
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property ReserveAmount As Decimal
        Public Property PortOfLoading As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea liability incident screens after the broker amends the slip.
    ''' </summary>
    Public Class EmeaLiabilityIncidentService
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
        ''' Emea liability incident reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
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
        ''' Emea liability incident reports on for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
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
        ''' Emea liability incident approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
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
        ''' Emea liability incident allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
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
        ''' Emea liability incident loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident extracts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability incident allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaLiabilityIncidentByBroker(ByVal reserveAmount As Decimal) As List(Of EmeaLiabilityIncidentServiceRow)
            Dim result As New List(Of EmeaLiabilityIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, LIABILITY_REF, LIEN_FLAG, REMARKS, LINE_COUNT FROM dbo.EMEA_LIABILITY_INCIDENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability incident reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability incident re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityIncidentByPeriod(ByVal lienFlag As Boolean) As List(Of EmeaLiabilityIncidentServiceRow)
            Dim result As New List(Of EmeaLiabilityIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, LIABILITY_REF, LIEN_FLAG, REMARKS, LINE_COUNT FROM dbo.EMEA_LIABILITY_INCIDENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability incident reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability incident recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability incident reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaLiabilityIncidentByPeriod2(ByVal lineCount As Integer) As List(Of EmeaLiabilityIncidentServiceRow)
            Dim result As New List(Of EmeaLiabilityIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, LIABILITY_REF, LIEN_FLAG, REMARKS, LINE_COUNT FROM dbo.EMEA_LIABILITY_INCIDENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability incident archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks3(ByVal rec As EmeaLiabilityIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
