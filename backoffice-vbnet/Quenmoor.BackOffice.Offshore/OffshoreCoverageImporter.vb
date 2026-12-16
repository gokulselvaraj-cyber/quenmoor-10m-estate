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
    Public Class OffshoreCoverageImporterRow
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
    ''' Offshore coverage re-rates for the claims handler queue.
    ''' </summary>
    Public Class OffshoreCoverageImporter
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
        ''' Offshore coverage screens for the nightly close.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage enriches for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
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
        ''' Offshore coverage screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage screens for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreCoverageOpen(ByVal coverageNo As String) As List(Of OffshoreCoverageImporterRow)
            Dim result As New List(Of OffshoreCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE COVERAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", coverageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageImporterRow()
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
        ''' Offshore coverage reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore coverage reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreCoverageOpen2(ByVal updatedTs As DateTime) As List(Of OffshoreCoverageImporterRow)
            Dim result As New List(Of OffshoreCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageImporterRow()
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
        ''' Offshore coverage archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore coverage flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreCoverageByBroker(ByVal grossAmount As Decimal) As List(Of OffshoreCoverageImporterRow)
            Dim result As New List(Of OffshoreCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageImporterRow()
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
        ''' Offshore coverage enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreCoverageByPeriod(ByVal offshoreRef As String) As List(Of OffshoreCoverageImporterRow)
            Dim result As New List(Of OffshoreCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM dbo.OFFSHORE_COVERAGE WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCoverageImporterRow()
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
        ''' Offshore coverage archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCoverageNo2(ByVal rec As OffshoreCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
