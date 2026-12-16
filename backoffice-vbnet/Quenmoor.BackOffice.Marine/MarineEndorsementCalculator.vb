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

    ''' <summary>Marine endorsement record as stored by the back office.</summary>
    Public Class MarineEndorsementCalculatorRow
        Public Property EndorsementNo As String
        Public Property MarineRef As String
        Public Property LienFlag As Boolean
        Public Property RatePct As Decimal
        Public Property TreatyRef As String
        Public Property ExpiryDate As Date
        Public Property TaxAmount As Decimal
        Public Property LineCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Marine endorsement extracts for the quarter-end accrual.
    ''' </summary>
    Public Class MarineEndorsementCalculator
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
        ''' Marine endorsement screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement screens for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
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
        ''' Marine endorsement loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineEndorsementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine endorsement approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineEndorsementByStatus(ByVal brokerRef As String) As List(Of MarineEndorsementCalculatorRow)
            Dim result As New List(Of MarineEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM dbo.MARINE_ENDORSEMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine endorsement re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine endorsement re-rates for the nightly close.
        ''' </summary>
        Public Function FindMarineEndorsementByPeriod(ByVal treatyRef As String) As List(Of MarineEndorsementCalculatorRow)
            Dim result As New List(Of MarineEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM dbo.MARINE_ENDORSEMENT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine endorsement reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindMarineEndorsementByPeriod2(ByVal marineRef As String) As List(Of MarineEndorsementCalculatorRow)
            Dim result As New List(Of MarineEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM dbo.MARINE_ENDORSEMENT WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine endorsement recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineEndorsementByKey(ByVal brokerRef As String) As List(Of MarineEndorsementCalculatorRow)
            Dim result As New List(Of MarineEndorsementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, TREATY_REF FROM dbo.MARINE_ENDORSEMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineEndorsementCalculatorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine endorsement recalculates for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
