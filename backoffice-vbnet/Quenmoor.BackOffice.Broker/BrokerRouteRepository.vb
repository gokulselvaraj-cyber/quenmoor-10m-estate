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
    Public Class BrokerRouteRepositoryRow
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
    ''' Broker route enriches for the claims handler queue.
    ''' </summary>
    Public Class BrokerRouteRepository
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
        ''' Broker route flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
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
        ''' Broker route validates for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route archives for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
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
        ''' Broker route approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker route screens for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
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
        ''' Broker route reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerRouteByBroker(ByVal contactEmail As String) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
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
        ''' Broker route allocates for the nightly close.
        ''' </summary>
        Public Function FindBrokerRouteByPeriod(ByVal netAmount As Decimal) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route flags before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerRouteByBroker2(ByVal cargoClass As String) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker route reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker route approves so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerRouteByBroker3(ByVal brokerRef As String) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerRouteByKey(ByVal lineCount As Integer) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route validates so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerRouteByBroker4(ByVal perilCode As String) As List(Of BrokerRouteRepositoryRow)
            Dim result As New List(Of BrokerRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, BROKER_REF, LINE_COUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.BROKER_ROUTE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRouteRepositoryRow()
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
        ''' Broker route recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount3(ByVal rec As BrokerRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
