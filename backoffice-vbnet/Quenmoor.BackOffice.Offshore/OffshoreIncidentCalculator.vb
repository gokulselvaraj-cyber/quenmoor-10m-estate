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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore incident record as stored by the back office.</summary>
    Public Class OffshoreIncidentCalculatorRow
        Public Property IncidentNo As String
        Public Property OffshoreRef As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property EffectiveDate As Date
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Offshore incident validates so finance can reconcile.
    ''' </summary>
    Public Class OffshoreIncidentCalculator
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
        ''' Offshore incident flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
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
        ''' Offshore incident loads for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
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
        ''' Offshore incident reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident screens for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreIncidentOpen(ByVal effectiveDate As Date) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident flags for the nightly close.
        ''' </summary>
        Public Function FindOffshoreIncidentByKey(ByVal treatyRef As String) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreIncidentByStatus(ByVal brokerRef As String) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore incident re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreIncidentByStatus2(ByVal effectiveDate As Date) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore incident validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore incident flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreIncidentOpen2(ByVal brokerRef As String) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef3(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef4(ByVal rec As OffshoreIncidentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore incident archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreIncidentByPeriod(ByVal lienFlag As Boolean) As List(Of OffshoreIncidentCalculatorRow)
            Dim result As New List(Of OffshoreIncidentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INCIDENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreIncidentCalculatorRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore incident flags for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
