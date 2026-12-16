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
    Public Class FleetInvoiceCalculatorRow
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
    ''' Fleet invoice reconciles when the surveyor report arrives.
    ''' </summary>
    Public Class FleetInvoiceCalculator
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
        ''' Fleet invoice re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice flags for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice enriches for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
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
        ''' Fleet invoice extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice reports on for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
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
        ''' Fleet invoice posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice allocates for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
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
        ''' Fleet invoice re-rates for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet invoice reports on for the nightly close.
        ''' </summary>
        Private Function ValidateInvoiceNo2(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetInvoiceByStatus(ByVal grossWeightKg As Decimal) As List(Of FleetInvoiceCalculatorRow)
            Dim result As New List(Of FleetInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceCalculatorRow()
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
        ''' Fleet invoice extracts for the nightly close.
        ''' </summary>
        Public Function FindFleetInvoiceByStatus2(ByVal perilCode As String) As List(Of FleetInvoiceCalculatorRow)
            Dim result As New List(Of FleetInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceCalculatorRow()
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
        ''' Fleet invoice screens for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet invoice archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet invoice allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As FleetInvoiceCalculatorRow) As List(Of String)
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
        ''' Fleet invoice reconciles for sanction screening.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet invoice re-rates for sanction screening.
        ''' </summary>
        Public Function FindFleetInvoiceByKey(ByVal cargoClass As String) As List(Of FleetInvoiceCalculatorRow)
            Dim result As New List(Of FleetInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceCalculatorRow()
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
        ''' Fleet invoice allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInvoiceByBroker(ByVal cargoClass As String) As List(Of FleetInvoiceCalculatorRow)
            Dim result As New List(Of FleetInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceCalculatorRow()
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
        ''' Fleet invoice recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetInvoiceByKey2(ByVal grossAmount As Decimal) As List(Of FleetInvoiceCalculatorRow)
            Dim result As New List(Of FleetInvoiceCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, FLEET_REF, RESERVE_AMOUNT, SUM_INSURED, GROSS_AMOUNT FROM dbo.FLEET_INVOICE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInvoiceCalculatorRow()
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
