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

    ''' <summary>Inland salvage record as stored by the back office.</summary>
    Public Class InlandSalvageCalculatorRow
        Public Property SalvageNo As String
        Public Property InlandRef As String
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal
        Public Property InsuredName As String
        Public Property ApprovedFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property LineCount As Integer
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean
        Public Property CargoClass As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland salvage posts for the monthly bordereau.
    ''' </summary>
    Public Class InlandSalvageCalculator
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
        ''' Inland salvage reports on for sanction screening.
        ''' </summary>
        Private Function ValidateSalvageNo(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SalvageNo) Then
                problems.Add("Salvage no is required")
            ElseIf rec.SalvageNo.Length > 12 Then
                problems.Add("Salvage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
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
        ''' Inland salvage recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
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
        ''' Inland salvage validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland salvage enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandSalvageCalculatorRow) As List(Of String)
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
        ''' Inland salvage flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandSalvageByKey(ByVal insuredName As String) As List(Of InlandSalvageCalculatorRow)
            Dim result As New List(Of InlandSalvageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM dbo.INLAND_SALVAGE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSalvageCalculatorRow()
                            rec.SalvageNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.InsuredName = rdr.GetString(4)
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
