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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland cession record as stored by the back office.</summary>
    Public Class InlandCessionImporterRow
        Public Property CessionNo As String
        Public Property InlandRef As String
        Public Property PortOfDischarge As String
        Public Property StatusCode As String
        Public Property EffectiveDate As Date
        Public Property CancelledFlag As Boolean
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property InsuredName As String
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Inland cession reverses ahead of the audit cut-off.
    ''' </summary>
    Public Class InlandCessionImporter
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
        ''' Inland cession allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession archives for sanction screening.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandCessionImporterRow) As List(Of String)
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
        ''' Inland cession posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland cession flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As InlandCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland cession posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland cession re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandCessionByBroker(ByVal createdBy As String) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindInlandCessionByBroker2(ByVal portOfDischarge As String) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandCessionOpen(ByVal inlandRef As String) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandCessionOpen2(ByVal portOfDischarge As String) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession loads after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandCessionByPeriod(ByVal statusCode As String) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession reports on for the claims handler queue.
        ''' </summary>
        Public Function FindInlandCessionByKey(ByVal updatedTs As DateTime) As List(Of InlandCessionImporterRow)
            Dim result As New List(Of InlandCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, INLAND_REF, PORT_OF_DISCHARGE, STATUS_CODE, EFFECTIVE_DATE FROM dbo.INLAND_CESSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland cession screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
