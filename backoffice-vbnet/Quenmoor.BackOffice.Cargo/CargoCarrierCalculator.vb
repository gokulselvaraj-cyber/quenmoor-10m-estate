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

    ''' <summary>Cargo carrier record as stored by the back office.</summary>
    Public Class CargoCarrierCalculatorRow
        Public Property CarrierNo As String
        Public Property CargoRef As String
        Public Property CargoClass As String
        Public Property DeductibleAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property ApprovedFlag As Boolean
        Public Property InsuredName As String
        Public Property Priority As Integer
        Public Property Remarks As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Cargo carrier flags after the broker amends the slip.
    ''' </summary>
    Public Class CargoCarrierCalculator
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
        ''' Cargo carrier flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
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
        ''' Cargo carrier flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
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
        ''' Cargo carrier screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier posts for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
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
        ''' Cargo carrier re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier posts for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier approves for the nightly close.
        ''' </summary>
        Public Function FindCargoCarrierByStatus(ByVal portOfLoading As String) As List(Of CargoCarrierCalculatorRow)
            Dim result As New List(Of CargoCarrierCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM dbo.CARGO_CARRIER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCarrierCalculatorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo carrier allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo carrier reverses for sanction screening.
        ''' </summary>
        Public Function FindCargoCarrierByKey(ByVal cargoRef As String) As List(Of CargoCarrierCalculatorRow)
            Dim result As New List(Of CargoCarrierCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM dbo.CARGO_CARRIER WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCarrierCalculatorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo carrier enriches so finance can reconcile.
        ''' </summary>
        Public Function FindCargoCarrierByPeriod(ByVal priority As Integer) As List(Of CargoCarrierCalculatorRow)
            Dim result As New List(Of CargoCarrierCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM dbo.CARGO_CARRIER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCarrierCalculatorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo carrier posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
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
        ''' Cargo carrier approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As CargoCarrierCalculatorRow) As List(Of String)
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
        ''' Cargo carrier enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoCarrierByKey2(ByVal currencyCode As String) As List(Of CargoCarrierCalculatorRow)
            Dim result As New List(Of CargoCarrierCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM dbo.CARGO_CARRIER WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCarrierCalculatorRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
