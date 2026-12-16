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

    ''' <summary>Broker cancellation record as stored by the back office.</summary>
    Public Class BrokerCancellationCalculatorRow
        Public Property CancellationNo As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property LineCount As Integer
        Public Property PortOfDischarge As String
        Public Property GrossAmount As Decimal
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Broker cancellation validates for the nightly close.
    ''' </summary>
    Public Class BrokerCancellationCalculator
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
        ''' Broker cancellation flags for the nightly close.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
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
        ''' Broker cancellation re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerCancellationOpen(ByVal lineCount As Integer) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation reports on so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerCancellationByStatus(ByVal grossAmount As Decimal) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation validates so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerCancellationByStatus2(ByVal cancellationNo As String) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE CANCELLATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancellationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation validates once the treaty year rolls over.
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
        ''' Broker cancellation allocates for sanction screening.
        ''' </summary>
        Public Function FindBrokerCancellationOpen2(ByVal surveyorRef As String) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation recalculates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker cancellation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancellationNo2(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker cancellation allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker cancellation extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerCancellationByKey(ByVal surveyorRef As String) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation screens before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerCancellationByBroker(ByVal portOfDischarge As String) As List(Of BrokerCancellationCalculatorRow)
            Dim result As New List(Of BrokerCancellationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, BROKER_REF, CURRENCY_CODE, CREATED_BY, LIEN_FLAG FROM dbo.BROKER_CANCELLATION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCancellationCalculatorRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy3(ByVal rec As BrokerCancellationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
