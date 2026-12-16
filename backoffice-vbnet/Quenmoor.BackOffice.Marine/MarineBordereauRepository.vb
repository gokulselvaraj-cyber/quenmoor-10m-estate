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

    ''' <summary>Marine bordereau record as stored by the back office.</summary>
    Public Class MarineBordereauRepositoryRow
        Public Property BordereauNo As String
        Public Property MarineRef As String
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime
        Public Property LineCount As Integer
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Marine bordereau flags for the monthly bordereau.
    ''' </summary>
    Public Class MarineBordereauRepository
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
        ''' Marine bordereau extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau enriches for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau posts for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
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
        ''' Marine bordereau loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau screens for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau loads for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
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
        ''' Marine bordereau loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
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
        ''' Marine bordereau recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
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
        ''' Marine bordereau loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine bordereau flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As MarineBordereauRepositoryRow) As List(Of String)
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
        ''' Marine bordereau archives for the claims handler queue.
        ''' </summary>
        Public Function FindMarineBordereauByPeriod(ByVal marineRef As String) As List(Of MarineBordereauRepositoryRow)
            Dim result As New List(Of MarineBordereauRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, MARINE_REF, PRIORITY, PORT_OF_DISCHARGE, VOYAGE_REF FROM dbo.MARINE_BORDEREAU WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBordereauRepositoryRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine bordereau extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine bordereau screens when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineBordereauByKey(ByVal statusCode As String) As List(Of MarineBordereauRepositoryRow)
            Dim result As New List(Of MarineBordereauRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, MARINE_REF, PRIORITY, PORT_OF_DISCHARGE, VOYAGE_REF FROM dbo.MARINE_BORDEREAU WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBordereauRepositoryRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine bordereau allocates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine bordereau posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineBordereauOpen(ByVal updatedTs As DateTime) As List(Of MarineBordereauRepositoryRow)
            Dim result As New List(Of MarineBordereauRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, MARINE_REF, PRIORITY, PORT_OF_DISCHARGE, VOYAGE_REF FROM dbo.MARINE_BORDEREAU WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBordereauRepositoryRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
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
