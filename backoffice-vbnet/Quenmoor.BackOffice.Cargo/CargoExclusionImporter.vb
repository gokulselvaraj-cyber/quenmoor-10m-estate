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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo exclusion record as stored by the back office.</summary>
    Public Class CargoExclusionImporterRow
        Public Property ExclusionNo As String
        Public Property CargoRef As String
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Cargo exclusion reverses for the claims handler queue.
    ''' </summary>
    Public Class CargoExclusionImporter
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
        ''' Cargo exclusion posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoExclusionImporterRow) As List(Of String)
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
        ''' Cargo exclusion loads for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoExclusionImporterRow) As List(Of String)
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
        ''' Cargo exclusion validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion reports on for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoExclusionImporterRow) As List(Of String)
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
        ''' Cargo exclusion screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoExclusionImporterRow) As List(Of String)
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
        ''' Cargo exclusion extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoExclusionOpen(ByVal brokerRef As String) As List(Of CargoExclusionImporterRow)
            Dim result As New List(Of CargoExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM dbo.CARGO_EXCLUSION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exclusion reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo exclusion reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoExclusionByPeriod(ByVal netAmount As Decimal) As List(Of CargoExclusionImporterRow)
            Dim result As New List(Of CargoExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM dbo.CARGO_EXCLUSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exclusion posts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As CargoExclusionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exclusion validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo exclusion recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoExclusionByPeriod2(ByVal netAmount As Decimal) As List(Of CargoExclusionImporterRow)
            Dim result As New List(Of CargoExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM dbo.CARGO_EXCLUSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exclusion screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoExclusionByKey(ByVal ratePct As Decimal) As List(Of CargoExclusionImporterRow)
            Dim result As New List(Of CargoExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM dbo.CARGO_EXCLUSION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exclusion posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoExclusionByStatus(ByVal reserveAmount As Decimal) As List(Of CargoExclusionImporterRow)
            Dim result As New List(Of CargoExclusionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM dbo.CARGO_EXCLUSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExclusionImporterRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PerilCode = rdr.GetString(4)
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
