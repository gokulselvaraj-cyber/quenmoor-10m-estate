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

    ''' <summary>Offshore port record as stored by the back office.</summary>
    Public Class OffshorePortCalculatorRow
        Public Property PortNo As String
        Public Property OffshoreRef As String
        Public Property BrokerRef As String
        Public Property SurveyorRef As String
        Public Property GrossAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Offshore port allocates when the surveyor report arrives.
    ''' </summary>
    Public Class OffshorePortCalculator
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
        ''' Offshore port recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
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
        ''' Offshore port reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port allocates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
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
        ''' Offshore port extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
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
        ''' Offshore port validates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshorePortCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore port recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshorePortByBroker(ByVal surveyorRef As String) As List(Of OffshorePortCalculatorRow)
            Dim result As New List(Of OffshorePortCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM dbo.OFFSHORE_PORT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePortCalculatorRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore port flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore port screens before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshorePortByKey(ByVal offshoreRef As String) As List(Of OffshorePortCalculatorRow)
            Dim result As New List(Of OffshorePortCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM dbo.OFFSHORE_PORT WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePortCalculatorRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
