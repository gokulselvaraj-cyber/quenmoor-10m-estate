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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo invoice record as stored by the back office.</summary>
    Public Class CargoInvoiceImporterRow
        Public Property InvoiceNo As String
        Public Property CargoRef As String
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property InsuredName As String
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Cargo invoice loads ahead of the audit cut-off.
    ''' </summary>
    Public Class CargoInvoiceImporter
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
        ''' Cargo invoice re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice screens for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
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
        ''' Cargo invoice recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice recalculates for the nightly close.
        ''' </summary>
        Public Function FindCargoInvoiceByPeriod(ByVal reserveAmount As Decimal) As List(Of CargoInvoiceImporterRow)
            Dim result As New List(Of CargoInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice extracts for the nightly close.
        ''' </summary>
        Public Function FindCargoInvoiceByPeriod2(ByVal quantity As Integer) As List(Of CargoInvoiceImporterRow)
            Dim result As New List(Of CargoInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice archives when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoInvoiceByBroker(ByVal cargoRef As String) As List(Of CargoInvoiceImporterRow)
            Dim result As New List(Of CargoInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo invoice screens for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As CargoInvoiceImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo invoice recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoInvoiceByPeriod3(ByVal perilCode As String) As List(Of CargoInvoiceImporterRow)
            Dim result As New List(Of CargoInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo invoice validates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoInvoiceOpen(ByVal voyageRef As String) As List(Of CargoInvoiceImporterRow)
            Dim result As New List(Of CargoInvoiceImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, CARGO_REF, RESERVE_AMOUNT, PRIORITY, LIEN_FLAG FROM dbo.CARGO_INVOICE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoInvoiceImporterRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.Priority = rdr.GetInt32(3)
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
