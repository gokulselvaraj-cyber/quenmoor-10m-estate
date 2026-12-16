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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project route record as stored by the back office.</summary>
    Public Class ProjectRouteImporterRow
        Public Property RouteNo As String
        Public Property ProjectRef As String
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property PortOfLoading As String
        Public Property ContainerCount As Integer
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Project route reports on for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectRouteImporter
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
        ''' Project route screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As ProjectRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project route reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project route extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project route extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project route reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectRouteImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project route flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ProjectRouteImporterRow) As List(Of String)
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
        ''' Project route enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectRouteByPeriod(ByVal deductibleAmount As Decimal) As List(Of ProjectRouteImporterRow)
            Dim result As New List(Of ProjectRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM dbo.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project route extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project route reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindProjectRouteByStatus(ByVal deductibleAmount As Decimal) As List(Of ProjectRouteImporterRow)
            Dim result As New List(Of ProjectRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM dbo.PROJECT_ROUTE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project route loads for the nightly close.
        ''' </summary>
        Public Function FindProjectRouteByPeriod2(ByVal grossAmount As Decimal) As List(Of ProjectRouteImporterRow)
            Dim result As New List(Of ProjectRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM dbo.PROJECT_ROUTE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project route validates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project route re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectRouteOpen(ByVal projectRef As String) As List(Of ProjectRouteImporterRow)
            Dim result As New List(Of ProjectRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM dbo.PROJECT_ROUTE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project route flags for sanction screening.
        ''' </summary>
        Public Function FindProjectRouteByKey(ByVal taxAmount As Decimal) As List(Of ProjectRouteImporterRow)
            Dim result As New List(Of ProjectRouteImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, PROJECT_REF, DEDUCTIBLE_AMOUNT, GROSS_WEIGHT_KG, GROSS_AMOUNT FROM dbo.PROJECT_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectRouteImporterRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
