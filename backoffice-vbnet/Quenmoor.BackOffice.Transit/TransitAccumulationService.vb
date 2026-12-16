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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit accumulation record as stored by the back office.</summary>
    Public Class TransitAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property TransitRef As String
        Public Property LineCount As Integer
        Public Property BrokerRef As String
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String
        Public Property GrossWeightKg As Decimal
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Transit accumulation archives ahead of the audit cut-off.
    ''' </summary>
    Public Class TransitAccumulationService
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
        ''' Transit accumulation archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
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
        ''' Transit accumulation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation screens for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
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
        ''' Transit accumulation enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation posts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAccumulationNo2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation flags after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitAccumulationByPeriod(ByVal brokerRef As String) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation allocates for sanction screening.
        ''' </summary>
        Public Function FindTransitAccumulationOpen(ByVal lineCount As Integer) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitAccumulationOpen2(ByVal brokerRef As String) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus(ByVal remarks As String) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation allocates for the claims handler queue.
        ''' </summary>
        Public Function FindTransitAccumulationByPeriod2(ByVal transitRef As String) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation archives when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus2(ByVal reserveAmount As Decimal) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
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
        ''' Transit accumulation reconciles for sanction screening.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus3(ByVal brokerRef As String) As List(Of TransitAccumulationServiceRow)
            Dim result As New List(Of TransitAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit accumulation screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit accumulation flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As TransitAccumulationServiceRow) As List(Of String)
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
        ''' Transit accumulation reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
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
