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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance payment record as stored by the back office.</summary>
    Public Class ReinsurancePaymentCalculatorRow
        Public Property PaymentNo As String
        Public Property ReinsuranceRef As String
        Public Property PerilCode As String
        Public Property ReserveAmount As Decimal
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Reinsurance payment validates for sanction screening.
    ''' </summary>
    Public Class ReinsurancePaymentCalculator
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
        ''' Reinsurance payment loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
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
        ''' Reinsurance payment extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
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
        ''' Reinsurance payment screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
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
        ''' Reinsurance payment archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment recalculates for the nightly close.
        ''' </summary>
        Public Function FindReinsurancePaymentByPeriod(ByVal perilCode As String) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsurancePaymentByPeriod2(ByVal createdBy As String) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance payment reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsurancePaymentByKey(ByVal expiryDate As Date) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsurancePaymentOpen(ByVal reinsuranceRef As String) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment flags after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsurancePaymentByKey2(ByVal paymentNo As String) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE PAYMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", paymentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment allocates for sanction screening.
        ''' </summary>
        Public Function FindReinsurancePaymentByKey3(ByVal cargoClass As String) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment enriches for the claims handler queue.
        ''' </summary>
        Public Function FindReinsurancePaymentByPeriod3(ByVal deductibleAmount As Decimal) As List(Of ReinsurancePaymentCalculatorRow)
            Dim result As New List(Of ReinsurancePaymentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, REINSURANCE_REF, PERIL_CODE, RESERVE_AMOUNT, CREATED_BY FROM dbo.REINSURANCE_PAYMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsurancePaymentCalculatorRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As ReinsurancePaymentCalculatorRow) As List(Of String)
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
        ''' Reinsurance payment recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
