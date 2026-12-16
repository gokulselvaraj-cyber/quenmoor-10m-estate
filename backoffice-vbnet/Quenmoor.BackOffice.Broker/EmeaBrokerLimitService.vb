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

    ''' <summary>Emea broker limit record as stored by the back office.</summary>
    Public Class EmeaBrokerLimitServiceRow
        Public Property LimitNo As String
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property TreatyRef As String
        Public Property StatusCode As String
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea broker limit recalculates when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaBrokerLimitService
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
        ''' Emea broker limit allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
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
        ''' Emea broker limit screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit screens for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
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
        ''' Emea broker limit loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerLimitByPeriod(ByVal settlementDate As Date) As List(Of EmeaBrokerLimitServiceRow)
            Dim result As New List(Of EmeaBrokerLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, BROKER_REF, VESSEL_NAME, CONTAINER_COUNT, TREATY_REF FROM dbo.EMEA_BROKER_LIMIT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker limit extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker limit approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerLimitByPeriod2(ByVal limitNo As String) As List(Of EmeaBrokerLimitServiceRow)
            Dim result As New List(Of EmeaBrokerLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, BROKER_REF, VESSEL_NAME, CONTAINER_COUNT, TREATY_REF FROM dbo.EMEA_BROKER_LIMIT WHERE LIMIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", limitNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker limit loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerLimitByBroker(ByVal containerCount As Integer) As List(Of EmeaBrokerLimitServiceRow)
            Dim result As New List(Of EmeaBrokerLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, BROKER_REF, VESSEL_NAME, CONTAINER_COUNT, TREATY_REF FROM dbo.EMEA_BROKER_LIMIT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker limit posts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaBrokerLimitByStatus(ByVal treatyRef As String) As List(Of EmeaBrokerLimitServiceRow)
            Dim result As New List(Of EmeaBrokerLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, BROKER_REF, VESSEL_NAME, CONTAINER_COUNT, TREATY_REF FROM dbo.EMEA_BROKER_LIMIT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker limit reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLimitNo2(ByVal rec As EmeaBrokerLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker limit screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
