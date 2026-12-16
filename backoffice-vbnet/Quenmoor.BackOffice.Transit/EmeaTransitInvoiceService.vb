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

    ''' <summary>Emea transit invoice record as stored by the back office.</summary>
    Public Class EmeaTransitInvoiceServiceRow
        Public Property InvoiceNo As String
        Public Property TransitRef As String
        Public Property CancelledFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property VesselName As String
        Public Property LineCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CargoClass As String
        Public Property SurveyorRef As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Emea transit invoice recalculates ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaTransitInvoiceService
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
        ''' Emea transit invoice re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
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
        ''' Emea transit invoice reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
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
        ''' Emea transit invoice screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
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
        ''' Emea transit invoice approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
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
        ''' Emea transit invoice reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit invoice reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByPeriod(ByVal cancelledFlag As Boolean) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByPeriod2(ByVal containerCount As Integer) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit invoice flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice validates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByPeriod3(ByVal cancelledFlag As Boolean) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice reverses for the nightly close.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As EmeaTransitInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit invoice posts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceOpen(ByVal sumInsured As Decimal) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByPeriod4(ByVal quantity As Integer) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByStatus(ByVal cancelledFlag As Boolean) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit invoice recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitInvoiceByKey(ByVal invoiceNo As String) As List(Of EmeaTransitInvoiceServiceRow)
            Dim result As New List(Of EmeaTransitInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, CANCELLED_FLAG, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_TRANSIT_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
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
