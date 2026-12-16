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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore clause record as stored by the back office.</summary>
    Public Class OffshoreClauseCalculatorRow
        Public Property ClauseNo As String
        Public Property OffshoreRef As String
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property Quantity As Integer
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Offshore clause re-rates so finance can reconcile.
    ''' </summary>
    Public Class OffshoreClauseCalculator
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
        ''' Offshore clause screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateClauseNo(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClauseNo) Then
                problems.Add("Clause no is required")
            ElseIf rec.ClauseNo.Length > 12 Then
                problems.Add("Clause no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause flags after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreClauseOpen(ByVal sumInsured As Decimal) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreClauseByKey(ByVal grossAmount As Decimal) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore clause enriches for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity3(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreClauseByKey2(ByVal sumInsured As Decimal) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreClauseByBroker(ByVal reserveAmount As Decimal) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore clause validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity4(ByVal rec As OffshoreClauseCalculatorRow) As List(Of String)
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
        ''' Offshore clause reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreClauseOpen2(ByVal reserveAmount As Decimal) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreClauseByStatus(ByVal surveyorRef As String) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore clause re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreClauseByBroker2(ByVal quantity As Integer) As List(Of OffshoreClauseCalculatorRow)
            Dim result As New List(Of OffshoreClauseCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAUSE_NO, OFFSHORE_REF, GROSS_WEIGHT_KG, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_CLAUSE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreClauseCalculatorRow()
                            rec.ClauseNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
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
