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

    ''' <summary>Marine peril record as stored by the back office.</summary>
    Public Class MarinePerilImporterRow
        Public Property PerilNo As String
        Public Property MarineRef As String
        Public Property RatePct As Decimal
        Public Property SettlementDate As Date
        Public Property VesselName As String
        Public Property LineCount As Integer
        Public Property NetAmount As Decimal
        Public Property Priority As Integer
        Public Property TreatyRef As String
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine peril archives when the surveyor report arrives.
    ''' </summary>
    Public Class MarinePerilImporter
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
        ''' Marine peril reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril reports on for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril reports on for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarinePerilImporterRow) As List(Of String)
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
        ''' Marine peril reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarinePerilImporterRow) As List(Of String)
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
        ''' Marine peril re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarinePerilImporterRow) As List(Of String)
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
        ''' Marine peril reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindMarinePerilOpen(ByVal taxAmount As Decimal) As List(Of MarinePerilImporterRow)
            Dim result As New List(Of MarinePerilImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM dbo.MARINE_PERIL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePerilImporterRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine peril extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril posts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine peril reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine peril archives for the claims handler queue.
        ''' </summary>
        Public Function FindMarinePerilByPeriod(ByVal createdTs As DateTime) As List(Of MarinePerilImporterRow)
            Dim result As New List(Of MarinePerilImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, MARINE_REF, RATE_PCT, SETTLEMENT_DATE, VESSEL_NAME FROM dbo.MARINE_PERIL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarinePerilImporterRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine peril validates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine peril allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarinePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
