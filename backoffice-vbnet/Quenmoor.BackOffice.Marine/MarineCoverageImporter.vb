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

    ''' <summary>Marine coverage record as stored by the back office.</summary>
    Public Class MarineCoverageImporterRow
        Public Property CoverageNo As String
        Public Property MarineRef As String
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal
        Public Property Priority As Integer
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property PortOfLoading As String
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine coverage approves ahead of the audit cut-off.
    ''' </summary>
    Public Class MarineCoverageImporter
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
        ''' Marine coverage flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage screens for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineCoverageImporterRow) As List(Of String)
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
        ''' Marine coverage reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineCoverageImporterRow) As List(Of String)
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
        ''' Marine coverage extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineCoverageImporterRow) As List(Of String)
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
        ''' Marine coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineCoverageImporterRow) As List(Of String)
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
        ''' Marine coverage loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine coverage validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineCoverageOpen(ByVal treatyRef As String) As List(Of MarineCoverageImporterRow)
            Dim result As New List(Of MarineCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM dbo.MARINE_COVERAGE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine coverage recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineCoverageByStatus(ByVal grossAmount As Decimal) As List(Of MarineCoverageImporterRow)
            Dim result As New List(Of MarineCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM dbo.MARINE_COVERAGE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine coverage validates for the nightly close.
        ''' </summary>
        Public Function FindMarineCoverageByPeriod(ByVal portOfLoading As String) As List(Of MarineCoverageImporterRow)
            Dim result As New List(Of MarineCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM dbo.MARINE_COVERAGE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
