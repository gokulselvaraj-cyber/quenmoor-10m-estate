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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine tariff record as stored by the back office.</summary>
    Public Class MarineTariffProcessorRow
        Public Property TariffNo As String
        Public Property MarineRef As String
        Public Property GrossAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property Quantity As Integer
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Marine tariff flags for the quarter-end accrual.
    ''' </summary>
    Public Class MarineTariffProcessor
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
        ''' Marine tariff screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff screens for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineTariffProcessorRow) As List(Of String)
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
        ''' Marine tariff loads for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineTariffProcessorRow) As List(Of String)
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
        ''' Marine tariff recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineTariffProcessorRow) As List(Of String)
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
        ''' Marine tariff enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As MarineTariffProcessorRow) As List(Of String)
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
        ''' Marine tariff allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff reconciles for the nightly close.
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
        ''' Marine tariff reports on for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine tariff reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineTariffOpen(ByVal createdBy As String) As List(Of MarineTariffProcessorRow)
            Dim result As New List(Of MarineTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, GROSS_AMOUNT, DEDUCTIBLE_AMOUNT, NET_AMOUNT FROM dbo.MARINE_TARIFF WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine tariff flags after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine tariff posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineTariffByPeriod(ByVal marineRef As String) As List(Of MarineTariffProcessorRow)
            Dim result As New List(Of MarineTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, GROSS_AMOUNT, DEDUCTIBLE_AMOUNT, NET_AMOUNT FROM dbo.MARINE_TARIFF WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine tariff posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine tariff approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As MarineTariffProcessorRow) As List(Of String)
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
        ''' Marine tariff loads for sanction screening.
        ''' </summary>
        Public Function FindMarineTariffByBroker(ByVal deductibleAmount As Decimal) As List(Of MarineTariffProcessorRow)
            Dim result As New List(Of MarineTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, GROSS_AMOUNT, DEDUCTIBLE_AMOUNT, NET_AMOUNT FROM dbo.MARINE_TARIFF WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine tariff flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTariffNo2(ByVal rec As MarineTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine tariff recalculates for sanction screening.
        ''' </summary>
        Public Function FindMarineTariffOpen2(ByVal marineRef As String) As List(Of MarineTariffProcessorRow)
            Dim result As New List(Of MarineTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, GROSS_AMOUNT, DEDUCTIBLE_AMOUNT, NET_AMOUNT FROM dbo.MARINE_TARIFF WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine tariff reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineTariffByPeriod2(ByVal deductibleAmount As Decimal) As List(Of MarineTariffProcessorRow)
            Dim result As New List(Of MarineTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, GROSS_AMOUNT, DEDUCTIBLE_AMOUNT, NET_AMOUNT FROM dbo.MARINE_TARIFF WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
