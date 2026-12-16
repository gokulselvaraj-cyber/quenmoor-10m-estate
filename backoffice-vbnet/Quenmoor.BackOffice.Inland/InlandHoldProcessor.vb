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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland hold record as stored by the back office.</summary>
    Public Class InlandHoldProcessorRow
        Public Property HoldNo As String
        Public Property InlandRef As String
        Public Property PortOfDischarge As String
        Public Property SurveyorRef As String
        Public Property DeductibleAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property CreatedBy As String
        Public Property GrossWeightKg As Decimal
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Inland hold reports on once the treaty year rolls over.
    ''' </summary>
    Public Class InlandHoldProcessor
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
        ''' Inland hold reverses for sanction screening.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandHoldProcessorRow) As List(Of String)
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
        ''' Inland hold flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandHoldProcessorRow) As List(Of String)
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
        ''' Inland hold validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandHoldProcessorRow) As List(Of String)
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
        ''' Inland hold archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold re-rates for the nightly close.
        ''' </summary>
        Public Function FindInlandHoldByBroker(ByVal deductibleAmount As Decimal) As List(Of InlandHoldProcessorRow)
            Dim result As New List(Of InlandHoldProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM dbo.INLAND_HOLD WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandHoldProcessorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland hold approves for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland hold enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland hold allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland hold archives before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandHoldByStatus(ByVal netAmount As Decimal) As List(Of InlandHoldProcessorRow)
            Dim result As New List(Of InlandHoldProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM dbo.INLAND_HOLD WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandHoldProcessorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland hold recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland hold screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As InlandHoldProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland hold approves before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandHoldByPeriod(ByVal cancelledFlag As Boolean) As List(Of InlandHoldProcessorRow)
            Dim result As New List(Of InlandHoldProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM dbo.INLAND_HOLD WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandHoldProcessorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland hold flags for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandHoldByKey(ByVal insuredName As String) As List(Of InlandHoldProcessorRow)
            Dim result As New List(Of InlandHoldProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM dbo.INLAND_HOLD WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandHoldProcessorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland hold screens before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandHoldByBroker2(ByVal holdNo As String) As List(Of InlandHoldProcessorRow)
            Dim result As New List(Of InlandHoldProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM dbo.INLAND_HOLD WHERE HOLD_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", holdNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandHoldProcessorRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
