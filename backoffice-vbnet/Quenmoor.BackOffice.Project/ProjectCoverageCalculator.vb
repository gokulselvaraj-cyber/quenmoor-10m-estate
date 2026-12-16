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

    ''' <summary>Project coverage record as stored by the back office.</summary>
    Public Class ProjectCoverageCalculatorRow
        Public Property CoverageNo As String
        Public Property ProjectRef As String
        Public Property VoyageRef As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property UpdatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property LienFlag As Boolean
        Public Property StatusCode As String
        Public Property PortOfDischarge As String
        Public Property CargoClass As String
        Public Property CancelledFlag As Boolean
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Project coverage screens for the monthly bordereau.
    ''' </summary>
    Public Class ProjectCoverageCalculator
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
        ''' Project coverage reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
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
        ''' Project coverage validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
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
        ''' Project coverage archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectCoverageByKey(ByVal updatedTs As DateTime) As List(Of ProjectCoverageCalculatorRow)
            Dim result As New List(Of ProjectCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, PROJECT_REF, VOYAGE_REF, PERIL_CODE, SURVEYOR_REF FROM dbo.PROJECT_COVERAGE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project coverage archives for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectCoverageByStatus(ByVal grossWeightKg As Decimal) As List(Of ProjectCoverageCalculatorRow)
            Dim result As New List(Of ProjectCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, PROJECT_REF, VOYAGE_REF, PERIL_CODE, SURVEYOR_REF FROM dbo.PROJECT_COVERAGE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project coverage validates for the nightly close.
        ''' </summary>
        Public Function FindProjectCoverageOpen(ByVal deductibleAmount As Decimal) As List(Of ProjectCoverageCalculatorRow)
            Dim result As New List(Of ProjectCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, PROJECT_REF, VOYAGE_REF, PERIL_CODE, SURVEYOR_REF FROM dbo.PROJECT_COVERAGE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project coverage flags after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project coverage flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef3(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As ProjectCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project coverage loads once the treaty year rolls over.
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
        ''' Project coverage screens after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectCoverageByBroker(ByVal cancelledFlag As Boolean) As List(Of ProjectCoverageCalculatorRow)
            Dim result As New List(Of ProjectCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, PROJECT_REF, VOYAGE_REF, PERIL_CODE, SURVEYOR_REF FROM dbo.PROJECT_COVERAGE WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project coverage posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectCoverageOpen2(ByVal countryCode As String) As List(Of ProjectCoverageCalculatorRow)
            Dim result As New List(Of ProjectCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, PROJECT_REF, VOYAGE_REF, PERIL_CODE, SURVEYOR_REF FROM dbo.PROJECT_COVERAGE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
