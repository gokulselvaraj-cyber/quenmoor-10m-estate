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

    ''' <summary>Offshore coverage record as stored by the back office.</summary>
    Public Class OffshoreCoverageCalculatorRow
        Public Property CoverageNo As String
        Public Property OffshoreRef As String
        Public Property UpdatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property StatusCode As String
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Offshore coverage archives before it reaches the ledger.
    ''' </summary>
    Public Class OffshoreCoverageCalculator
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
        ''' Offshore coverage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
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
        ''' Offshore coverage enriches for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage extracts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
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
        ''' Offshore coverage allocates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage enriches for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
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
        ''' Offshore coverage flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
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
        ''' Offshore coverage re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreCoverageOpen(ByVal containerCount As Integer) As List(Of OffshoreCoverageCalculatorRow)
            Dim result As New List(Of OffshoreCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore coverage allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCoverageNo2(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreCoverageByPeriod(ByVal sumInsured As Decimal) As List(Of OffshoreCoverageCalculatorRow)
            Dim result As New List(Of OffshoreCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore coverage flags for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreCoverageByPeriod2(ByVal statusCode As String) As List(Of OffshoreCoverageCalculatorRow)
            Dim result As New List(Of OffshoreCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore coverage approves for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore coverage reports on for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As OffshoreCoverageCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreCoverageByPeriod3(ByVal sumInsured As Decimal) As List(Of OffshoreCoverageCalculatorRow)
            Dim result As New List(Of OffshoreCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore coverage archives after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreCoverageByKey(ByVal containerCount As Integer) As List(Of OffshoreCoverageCalculatorRow)
            Dim result As New List(Of OffshoreCoverageCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageCalculatorRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
