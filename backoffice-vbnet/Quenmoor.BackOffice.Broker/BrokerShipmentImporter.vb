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

    ''' <summary>Broker shipment record as stored by the back office.</summary>
    Public Class BrokerShipmentImporterRow
        Public Property ShipmentNo As String
        Public Property BrokerRef As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property LineCount As Integer
        Public Property TaxAmount As Decimal
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Broker shipment reports on so finance can reconcile.
    ''' </summary>
    Public Class BrokerShipmentImporter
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
        ''' Broker shipment approves for sanction screening.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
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
        ''' Broker shipment posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment enriches for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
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
        ''' Broker shipment flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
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
        ''' Broker shipment posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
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
        ''' Broker shipment validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment loads for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateShipmentNo2(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker shipment recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker shipment posts for the nightly close.
        ''' </summary>
        Public Function FindBrokerShipmentByPeriod(ByVal netAmount As Decimal) As List(Of BrokerShipmentImporterRow)
            Dim result As New List(Of BrokerShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.BROKER_SHIPMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker shipment loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As BrokerShipmentImporterRow) As List(Of String)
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
        ''' Broker shipment posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker shipment loads before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerShipmentByStatus(ByVal remarks As String) As List(Of BrokerShipmentImporterRow)
            Dim result As New List(Of BrokerShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.BROKER_SHIPMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker shipment reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerShipmentByKey(ByVal statusCode As String) As List(Of BrokerShipmentImporterRow)
            Dim result As New List(Of BrokerShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.BROKER_SHIPMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker shipment loads for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerShipmentByStatus2(ByVal taxAmount As Decimal) As List(Of BrokerShipmentImporterRow)
            Dim result As New List(Of BrokerShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.BROKER_SHIPMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker shipment recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerShipmentByBroker(ByVal statusCode As String) As List(Of BrokerShipmentImporterRow)
            Dim result As New List(Of BrokerShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, BROKER_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.BROKER_SHIPMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
