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

    ''' <summary>Emea broker adjuster record as stored by the back office.</summary>
    Public Class EmeaBrokerAdjusterServiceRow
        Public Property AdjusterNo As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property StatusCode As String
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Emea broker adjuster archives for the claims handler queue.
    ''' </summary>
    Public Class EmeaBrokerAdjusterService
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
        ''' Emea broker adjuster reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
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
        ''' Emea broker adjuster loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster screens for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster flags for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster recalculates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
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
        ''' Emea broker adjuster approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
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
        ''' Emea broker adjuster approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaBrokerAdjusterServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker adjuster allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaBrokerAdjusterByPeriod(ByVal insuredName As String) As List(Of EmeaBrokerAdjusterServiceRow)
            Dim result As New List(Of EmeaBrokerAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, BROKER_REF, NET_AMOUNT, PORT_OF_DISCHARGE, SETTLEMENT_DATE FROM dbo.EMEA_BROKER_ADJUSTER WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker adjuster reverses so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerAdjusterOpen(ByVal adjusterNo As String) As List(Of EmeaBrokerAdjusterServiceRow)
            Dim result As New List(Of EmeaBrokerAdjusterServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, BROKER_REF, NET_AMOUNT, PORT_OF_DISCHARGE, SETTLEMENT_DATE FROM dbo.EMEA_BROKER_ADJUSTER WHERE ADJUSTER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", adjusterNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerAdjusterServiceRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker adjuster reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
