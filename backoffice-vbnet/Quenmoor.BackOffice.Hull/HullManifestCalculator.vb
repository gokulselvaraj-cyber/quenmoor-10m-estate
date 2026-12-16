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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull manifest record as stored by the back office.</summary>
    Public Class HullManifestCalculatorRow
        Public Property ManifestNo As String
        Public Property HullRef As String
        Public Property StatusCode As String
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property LineCount As Integer
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Hull manifest enriches for the nightly close.
    ''' </summary>
    Public Class HullManifestCalculator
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
        ''' Hull manifest reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As HullManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull manifest allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull manifest loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull manifest enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull manifest validates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullManifestCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull manifest flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullManifestByStatus(ByVal cancelledFlag As Boolean) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull manifest recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull manifest reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity3(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest posts for the claims handler queue.
        ''' </summary>
        Public Function FindHullManifestByStatus2(ByVal grossAmount As Decimal) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull manifest loads for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull manifest posts for sanction screening.
        ''' </summary>
        Public Function FindHullManifestByKey(ByVal lineCount As Integer) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull manifest re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullManifestByBroker(ByVal cancelledFlag As Boolean) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull manifest reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull manifest flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull manifest posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull manifest extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As HullManifestCalculatorRow) As List(Of String)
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
        ''' Hull manifest extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindHullManifestByStatus3(ByVal lineCount As Integer) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull manifest loads after the broker amends the slip.
        ''' </summary>
        Public Function FindHullManifestOpen(ByVal manifestNo As String) As List(Of HullManifestCalculatorRow)
            Dim result As New List(Of HullManifestCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, HULL_REF, STATUS_CODE, TAX_AMOUNT, QUANTITY FROM dbo.HULL_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullManifestCalculatorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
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
