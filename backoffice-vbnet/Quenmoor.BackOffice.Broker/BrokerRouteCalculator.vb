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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker route record as stored by the back office.</summary>
    Public Class BrokerRouteCalculatorRow
        Public Property RouteNo As String
        Public Property BrokerRef As String
        Public Property LineCount As Integer
        Public Property CargoClass As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property ExpiryDate As Date
        Public Property Remarks As String
        Public Property VoyageRef As String
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker route extracts so finance can reconcile.
    ''' </summary>
    Public Class BrokerRouteCalculator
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
        ''' Broker route allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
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
        ''' Broker route approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route flags for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route archives for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route approves for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route allocates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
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
        ''' Broker route reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As BrokerRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerRouteByPeriod(ByVal brokerRef As String) As List(Of BrokerRouteCalculatorRow)
            Dim result As New List(Of BrokerRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker route flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerRouteByBroker(ByVal netAmount As Decimal) As List(Of BrokerRouteCalculatorRow)
            Dim result As New List(Of BrokerRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker route approves before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerRouteByStatus(ByVal voyageRef As String) As List(Of BrokerRouteCalculatorRow)
            Dim result As New List(Of BrokerRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker route re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerRouteByKey(ByVal routeNo As String) As List(Of BrokerRouteCalculatorRow)
            Dim result As New List(Of BrokerRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE ROUTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", routeNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CargoClass = rdr.GetString(3)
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
