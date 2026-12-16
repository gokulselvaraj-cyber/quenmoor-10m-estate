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

    ''' <summary>Marine slip record as stored by the back office.</summary>
    Public Class MarineSlipProcessorRow
        Public Property SlipNo As String
        Public Property MarineRef As String
        Public Property RatePct As Decimal
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal
        Public Property InsuredName As String
        Public Property LineCount As Integer
        Public Property CancelledFlag As Boolean
        Public Property Remarks As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Marine slip reverses for sanction screening.
    ''' </summary>
    Public Class MarineSlipProcessor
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
        ''' Marine slip flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip validates for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineSlipProcessorRow) As List(Of String)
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
        ''' Marine slip reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineSlipProcessorRow) As List(Of String)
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
        ''' Marine slip loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineSlipProcessorRow) As List(Of String)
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
        ''' Marine slip posts for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip flags for the claims handler queue.
        ''' </summary>
        Public Function FindMarineSlipByPeriod(ByVal lineCount As Integer) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine slip re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine slip loads so finance can reconcile.
        ''' </summary>
        Public Function FindMarineSlipByPeriod2(ByVal voyageRef As String) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip validates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine slip recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineSlipByBroker(ByVal slipNo As String) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineSlipByStatus(ByVal remarks As String) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip reconciles for sanction screening.
        ''' </summary>
        Public Function FindMarineSlipByBroker2(ByVal voyageRef As String) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As MarineSlipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine slip posts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine slip reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine slip archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineSlipByKey(ByVal ratePct As Decimal) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine slip extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineSlipByPeriod3(ByVal remarks As String) As List(Of MarineSlipProcessorRow)
            Dim result As New List(Of MarineSlipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, MARINE_REF, RATE_PCT, VOYAGE_REF, TAX_AMOUNT FROM dbo.MARINE_SLIP WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineSlipProcessorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
