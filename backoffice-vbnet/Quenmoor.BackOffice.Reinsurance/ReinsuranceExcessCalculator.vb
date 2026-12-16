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

    ''' <summary>Reinsurance excess record as stored by the back office.</summary>
    Public Class ReinsuranceExcessCalculatorRow
        Public Property ExcessNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedTs As DateTime
        Public Property Remarks As String
        Public Property TaxAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance excess archives after the broker amends the slip.
    ''' </summary>
    Public Class ReinsuranceExcessCalculator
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
        ''' Reinsurance excess archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess reverses for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceExcessByKey(ByVal currencyCode As String) As List(Of ReinsuranceExcessCalculatorRow)
            Dim result As New List(Of ReinsuranceExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM dbo.REINSURANCE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance excess approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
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
        ''' Reinsurance excess re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceExcessByPeriod(ByVal createdBy As String) As List(Of ReinsuranceExcessCalculatorRow)
            Dim result As New List(Of ReinsuranceExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM dbo.REINSURANCE_EXCESS WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance excess reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance excess recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance excess reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceExcessByStatus(ByVal currencyCode As String) As List(Of ReinsuranceExcessCalculatorRow)
            Dim result As New List(Of ReinsuranceExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM dbo.REINSURANCE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance excess reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExcessNo2(ByVal rec As ReinsuranceExcessCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance excess re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceExcessByKey2(ByVal lienFlag As Boolean) As List(Of ReinsuranceExcessCalculatorRow)
            Dim result As New List(Of ReinsuranceExcessCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM dbo.REINSURANCE_EXCESS WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExcessCalculatorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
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
