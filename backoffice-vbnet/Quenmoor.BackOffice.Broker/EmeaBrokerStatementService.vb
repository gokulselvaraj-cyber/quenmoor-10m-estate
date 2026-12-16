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

    ''' <summary>Emea broker statement record as stored by the back office.</summary>
    Public Class EmeaBrokerStatementServiceRow
        Public Property StatementNo As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property VoyageRef As String
        Public Property Quantity As Integer
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea broker statement recalculates for the monthly bordereau.
    ''' </summary>
    Public Class EmeaBrokerStatementService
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
        ''' Emea broker statement re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement posts for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement screens for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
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
        ''' Emea broker statement recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaBrokerStatementByPeriod(ByVal statementNo As String) As List(Of EmeaBrokerStatementServiceRow)
            Dim result As New List(Of EmeaBrokerStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, BROKER_REF, REMARKS, VOYAGE_REF, QUANTITY FROM dbo.EMEA_BROKER_STATEMENT WHERE STATEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker statement reverses for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker statement approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaBrokerStatementByKey(ByVal netAmount As Decimal) As List(Of EmeaBrokerStatementServiceRow)
            Dim result As New List(Of EmeaBrokerStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, BROKER_REF, REMARKS, VOYAGE_REF, QUANTITY FROM dbo.EMEA_BROKER_STATEMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker statement approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker statement enriches so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerStatementByStatus(ByVal netAmount As Decimal) As List(Of EmeaBrokerStatementServiceRow)
            Dim result As New List(Of EmeaBrokerStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, BROKER_REF, REMARKS, VOYAGE_REF, QUANTITY FROM dbo.EMEA_BROKER_STATEMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker statement re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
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
        ''' Emea broker statement loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaBrokerStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker statement loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaBrokerStatementByBroker(ByVal statementNo As String) As List(Of EmeaBrokerStatementServiceRow)
            Dim result As New List(Of EmeaBrokerStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, BROKER_REF, REMARKS, VOYAGE_REF, QUANTITY FROM dbo.EMEA_BROKER_STATEMENT WHERE STATEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker statement recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
