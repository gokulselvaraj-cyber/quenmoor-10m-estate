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

    ''' <summary>Transit route record as stored by the back office.</summary>
    Public Class TransitRouteImporterRow
        Public Property RouteNo As String
        Public Property TransitRef As String
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property LineCount As Integer
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Transit route reverses for the quarter-end accrual.
    ''' </summary>
    Public Class TransitRouteImporter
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
        ''' Transit route flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitRouteImporterRow) As List(Of String)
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
        ''' Transit route archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitRouteImporterRow) As List(Of String)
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
        ''' Transit route screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route allocates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitRouteOpen(ByVal lineCount As Integer) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitRouteByKey(ByVal transitRef As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitRouteByStatus(ByVal taxAmount As Decimal) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As TransitRouteImporterRow) As List(Of String)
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
        ''' Transit route archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitRouteByKey2(ByVal brokerRef As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit route enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As TransitRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit route posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitRouteByPeriod(ByVal transitRef As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route approves for sanction screening.
        ''' </summary>
        Public Function FindTransitRouteByKey3(ByVal transitRef As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route allocates so finance can reconcile.
        ''' </summary>
        Public Function FindTransitRouteOpen2(ByVal routeNo As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE ROUTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", routeNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitRouteByStatus2(ByVal routeNo As String) As List(Of TransitRouteImporterRow)
            Dim result As New List(Of TransitRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, RATE_PCT, BROKER_REF, PRIORITY FROM dbo.TRANSIT_ROUTE WHERE ROUTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", routeNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit route flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
