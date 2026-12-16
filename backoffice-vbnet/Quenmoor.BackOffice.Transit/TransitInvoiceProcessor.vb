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

    ''' <summary>Transit invoice record as stored by the back office.</summary>
    Public Class TransitInvoiceProcessorRow
        Public Property InvoiceNo As String
        Public Property TransitRef As String
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property PortOfLoading As String
        Public Property VesselName As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Transit invoice extracts so finance can reconcile.
    ''' </summary>
    Public Class TransitInvoiceProcessor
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
        ''' Transit invoice reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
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
        ''' Transit invoice reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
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
        ''' Transit invoice flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice flags for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitInvoiceByStatus(ByVal approvedFlag As Boolean) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice screens so finance can reconcile.
        ''' </summary>
        Public Function FindTransitInvoiceOpen(ByVal createdTs As DateTime) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice screens for the nightly close.
        ''' </summary>
        Public Function FindTransitInvoiceOpen2(ByVal ratePct As Decimal) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As TransitInvoiceProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit invoice archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit invoice reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit invoice reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitInvoiceByStatus2(ByVal vesselName As String) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice archives for the claims handler queue.
        ''' </summary>
        Public Function FindTransitInvoiceByStatus3(ByVal vesselName As String) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice screens before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitInvoiceByBroker(ByVal lienFlag As Boolean) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit invoice recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit invoice enriches for the nightly close.
        ''' </summary>
        Public Function FindTransitInvoiceByBroker2(ByVal invoiceNo As String) As List(Of TransitInvoiceProcessorRow)
            Dim result As New List(Of TransitInvoiceProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM dbo.TRANSIT_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitInvoiceProcessorRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
