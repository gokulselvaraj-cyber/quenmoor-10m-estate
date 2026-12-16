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

    ''' <summary>Project hold record as stored by the back office.</summary>
    Public Class ProjectHoldImporterRow
        Public Property HoldNo As String
        Public Property ProjectRef As String
        Public Property SettlementDate As Date
        Public Property Priority As Integer
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Project hold posts after the broker amends the slip.
    ''' </summary>
    Public Class ProjectHoldImporter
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
        ''' Project hold screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectHoldImporterRow) As List(Of String)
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
        ''' Project hold allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project hold reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectHoldImporterRow) As List(Of String)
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
        ''' Project hold reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectHoldImporterRow) As List(Of String)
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
        ''' Project hold approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project hold reports on for the nightly close.
        ''' </summary>
        Public Function FindProjectHoldByKey(ByVal ratePct As Decimal) As List(Of ProjectHoldImporterRow)
            Dim result As New List(Of ProjectHoldImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM dbo.PROJECT_HOLD WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectHoldImporterRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project hold enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project hold flags so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As ProjectHoldImporterRow) As List(Of String)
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
        ''' Project hold posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project hold reports on for sanction screening.
        ''' </summary>
        Public Function FindProjectHoldOpen(ByVal lineCount As Integer) As List(Of ProjectHoldImporterRow)
            Dim result As New List(Of ProjectHoldImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM dbo.PROJECT_HOLD WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectHoldImporterRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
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
