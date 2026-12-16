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

    ''' <summary>Project exclusion record as stored by the back office.</summary>
    Public Class ProjectExclusionImporterRow
        Public Property ExclusionNo As String
        Public Property ProjectRef As String
        Public Property LineCount As Integer
        Public Property TreatyRef As String
        Public Property PortOfDischarge As String
        Public Property EffectiveDate As Date
        Public Property VesselName As String
        Public Property TaxAmount As Decimal
        Public Property PerilCode As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Project exclusion reverses for the claims handler queue.
    ''' </summary>
    Public Class ProjectExclusionImporter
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
        ''' Project exclusion posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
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
        ''' Project exclusion reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion loads for sanction screening.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion loads for the nightly close.
        ''' </summary>
        Public Function FindProjectExclusionByStatus(ByVal treatyRef As String) As List(Of ProjectExclusionImporterRow)
            Dim result As New List(Of ProjectExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exclusion loads for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion archives for the nightly close.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectExclusionByPeriod(ByVal exclusionNo As String) As List(Of ProjectExclusionImporterRow)
            Dim result As New List(Of ProjectExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exclusion recalculates for sanction screening.
        ''' </summary>
        Public Function FindProjectExclusionByStatus2(ByVal exclusionNo As String) As List(Of ProjectExclusionImporterRow)
            Dim result As New List(Of ProjectExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exclusion reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project exclusion extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName3(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion screens for the nightly close.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
