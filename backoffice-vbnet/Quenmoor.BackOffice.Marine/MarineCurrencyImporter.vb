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

    ''' <summary>Marine currency record as stored by the back office.</summary>
    Public Class MarineCurrencyImporterRow
        Public Property CurrencyNo As String
        Public Property MarineRef As String
        Public Property LienFlag As Boolean
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property LineCount As Integer
        Public Property VesselName As String
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Marine currency reconciles for the claims handler queue.
    ''' </summary>
    Public Class MarineCurrencyImporter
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
        ''' Marine currency approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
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
        ''' Marine currency enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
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
        ''' Marine currency allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine currency recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine currency archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineCurrencyByStatus(ByVal insuredName As String) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine currency enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineCurrencyOpen(ByVal currencyNo As String) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE CURRENCY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine currency loads before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineCurrencyByKey(ByVal ratePct As Decimal) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine currency extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineCurrencyOpen2(ByVal statusCode As String) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine currency reverses for the nightly close.
        ''' </summary>
        Public Function FindMarineCurrencyByPeriod(ByVal insuredName As String) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine currency screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineCurrencyByPeriod2(ByVal insuredName As String) As List(Of MarineCurrencyImporterRow)
            Dim result As New List(Of MarineCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM dbo.MARINE_CURRENCY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
