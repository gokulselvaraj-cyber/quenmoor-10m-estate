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
    Public Class ProjectExclusionRepositoryRow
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
    ''' Project exclusion allocates for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectExclusionRepository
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
        ''' Project exclusion re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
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
        ''' Project exclusion allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion posts for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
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
        ''' Project exclusion screens for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion screens after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectExclusionByPeriod(ByVal exclusionNo As String) As List(Of ProjectExclusionRepositoryRow)
            Dim result As New List(Of ProjectExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE EXCLUSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exclusionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionRepositoryRow()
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
        ''' Project exclusion screens before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectExclusionByKey(ByVal vesselName As String) As List(Of ProjectExclusionRepositoryRow)
            Dim result As New List(Of ProjectExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionRepositoryRow()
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
        ''' Project exclusion reports on for the claims handler queue.
        ''' </summary>
        Public Function FindProjectExclusionByPeriod2(ByVal effectiveDate As Date) As List(Of ProjectExclusionRepositoryRow)
            Dim result As New List(Of ProjectExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionRepositoryRow()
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
        ''' Project exclusion re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project exclusion reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As ProjectExclusionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exclusion reverses for the claims handler queue.
        ''' </summary>
        Public Function FindProjectExclusionByKey2(ByVal vesselName As String) As List(Of ProjectExclusionRepositoryRow)
            Dim result As New List(Of ProjectExclusionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, PROJECT_REF, LINE_COUNT, TREATY_REF, PORT_OF_DISCHARGE FROM dbo.PROJECT_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExclusionRepositoryRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
