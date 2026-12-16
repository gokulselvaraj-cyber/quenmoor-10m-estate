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

    ''' <summary>Emea broker insured record as stored by the back office.</summary>
    Public Class EmeaBrokerInsuredServiceRow
        Public Property InsuredNo As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property ApprovedFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property Quantity As Integer
        Public Property CancelledFlag As Boolean
        Public Property VesselName As String
        Public Property PerilCode As String
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea broker insured recalculates before it reaches the ledger.
    ''' </summary>
    Public Class EmeaBrokerInsuredService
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
        ''' Emea broker insured posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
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
        ''' Emea broker insured posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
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
        ''' Emea broker insured loads for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured recalculates for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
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
        ''' Emea broker insured reverses once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker insured approves for the nightly close.
        ''' </summary>
        Public Function FindEmeaBrokerInsuredByBroker(ByVal reserveAmount As Decimal) As List(Of EmeaBrokerInsuredServiceRow)
            Dim result As New List(Of EmeaBrokerInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, REMARKS, APPROVED_FLAG, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSURED WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker insured extracts so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerInsuredByPeriod(ByVal portOfDischarge As String) As List(Of EmeaBrokerInsuredServiceRow)
            Dim result As New List(Of EmeaBrokerInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, REMARKS, APPROVED_FLAG, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSURED WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker insured approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaBrokerInsuredByPeriod2(ByVal portOfDischarge As String) As List(Of EmeaBrokerInsuredServiceRow)
            Dim result As New List(Of EmeaBrokerInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, REMARKS, APPROVED_FLAG, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSURED WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker insured reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaBrokerInsuredByBroker2(ByVal brokerRef As String) As List(Of EmeaBrokerInsuredServiceRow)
            Dim result As New List(Of EmeaBrokerInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, REMARKS, APPROVED_FLAG, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSURED WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker insured loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker insured reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker insured approves ahead of the audit cut-off.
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
        ''' Emea broker insured allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaBrokerInsuredByBroker3(ByVal approvedFlag As Boolean) As List(Of EmeaBrokerInsuredServiceRow)
            Dim result As New List(Of EmeaBrokerInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, BROKER_REF, REMARKS, APPROVED_FLAG, GROSS_WEIGHT_KG FROM dbo.EMEA_BROKER_INSURED WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker insured reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge3(ByVal rec As EmeaBrokerInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
