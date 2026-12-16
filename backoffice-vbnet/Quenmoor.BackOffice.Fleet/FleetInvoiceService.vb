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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet invoice record as stored by the back office.</summary>
    Public Class FleetInvoiceServiceRow
        Public Property InvoiceNo As String
        Public Property FleetRef As String
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property CountryCode As String
        Public Property CargoClass As String
        Public Property DeductibleAmount As Decimal
        Public Property PerilCode As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Fleet invoice extracts for sanction screening.
    ''' </summary>
    Public Class FleetInvoiceService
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
        ''' Fleet invoice enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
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
        ''' Fleet invoice enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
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
        ''' Fleet invoice flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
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
        ''' Fleet invoice reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice validates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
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
        ''' Fleet invoice reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetInvoiceOpen(ByVal grossWeightKg As Decimal) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetInvoiceByKey(ByVal fleetRef As String) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice approves for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetInvoiceByPeriod(ByVal countryCode As String) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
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
        ''' Fleet invoice reports on for sanction screening.
        ''' </summary>
        Public Function FindFleetInvoiceByBroker(ByVal reserveAmount As Decimal) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice validates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetInvoiceByPeriod2(ByVal invoiceNo As String) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet invoice enriches for the nightly close.
        ''' </summary>
        Public Function FindFleetInvoiceByPeriod3(ByVal invoiceNo As String) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE INVOICE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", invoiceNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet invoice re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As FleetInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInvoiceByBroker2(ByVal reserveAmount As Decimal) As List(Of FleetInvoiceServiceRow)
            Dim result As New List(Of FleetInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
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
