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

    ''' <summary>Cargo currency record as stored by the back office.</summary>
    Public Class CargoCurrencyCalculatorRow
        Public Property CurrencyNo As String
        Public Property CargoRef As String
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property SumInsured As Decimal
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property BrokerRef As String
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Cargo currency extracts after the broker amends the slip.
    ''' </summary>
    Public Class CargoCurrencyCalculator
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
        ''' Cargo currency allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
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
        ''' Cargo currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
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
        ''' Cargo currency loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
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
        ''' Cargo currency flags for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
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
        ''' Cargo currency allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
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
        ''' Cargo currency approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency posts for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoCurrencyByPeriod(ByVal lienFlag As Boolean) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo currency archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoCurrencyOpen(ByVal brokerRef As String) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo currency reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoCurrencyByBroker(ByVal grossWeightKg As Decimal) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo currency enriches for the claims handler queue.
        ''' </summary>
        Public Function FindCargoCurrencyByPeriod2(ByVal cancelledFlag As Boolean) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo currency allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoCurrencyByPeriod3(ByVal portOfDischarge As String) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo currency archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As CargoCurrencyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo currency archives before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoCurrencyByStatus(ByVal containerCount As Integer) As List(Of CargoCurrencyCalculatorRow)
            Dim result As New List(Of CargoCurrencyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, SUM_INSURED FROM dbo.CARGO_CURRENCY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCurrencyCalculatorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
