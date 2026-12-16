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

    ''' <summary>Hull excess record as stored by the back office.</summary>
    Public Class HullExcessCalculatorRow
        Public Property ExcessNo As String
        Public Property HullRef As String
        Public Property TaxAmount As Decimal
        Public Property CargoClass As String
        Public Property RatePct As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CountryCode As String
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Hull excess extracts for the claims handler queue.
    ''' </summary>
    Public Class HullExcessCalculator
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
        ''' Hull excess posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullExcessCalculatorRow) As List(Of String)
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
        ''' Hull excess loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullExcessCalculatorRow) As List(Of String)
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
        ''' Hull excess reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullExcessCalculatorRow) As List(Of String)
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
        ''' Hull excess re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull excess reverses for the claims handler queue.
        ''' </summary>
        Public Function FindHullExcessByStatus(ByVal ratePct As Decimal) As List(Of HullExcessCalculatorRow)
            Dim result As New List(Of HullExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM dbo.HULL_EXCESS WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull excess extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullExcessByBroker(ByVal hullRef As String) As List(Of HullExcessCalculatorRow)
            Dim result As New List(Of HullExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM dbo.HULL_EXCESS WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull excess screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullExcessByStatus2(ByVal quantity As Integer) As List(Of HullExcessCalculatorRow)
            Dim result As New List(Of HullExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM dbo.HULL_EXCESS WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull excess re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullExcessByStatus3(ByVal updatedTs As DateTime) As List(Of HullExcessCalculatorRow)
            Dim result As New List(Of HullExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, HULL_REF, TAX_AMOUNT, CARGO_CLASS, RATE_PCT FROM dbo.HULL_EXCESS WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull excess allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As HullExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
