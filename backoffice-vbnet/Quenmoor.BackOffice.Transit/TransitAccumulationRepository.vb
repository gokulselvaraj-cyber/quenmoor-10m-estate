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
    Public Class TransitAccumulationRepositoryRow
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
    ''' Transit accumulation loads so finance can reconcile.
    ''' </summary>
    Public Class TransitAccumulationRepository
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
        ''' Transit accumulation recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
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
        ''' Transit accumulation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitAccumulationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit accumulation archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus(ByVal countryCode As String) As List(Of TransitAccumulationRepositoryRow)
            Dim result As New List(Of TransitAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationRepositoryRow()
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
        ''' Transit accumulation reverses for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit accumulation extracts for the nightly close.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus2(ByVal currencyCode As String) As List(Of TransitAccumulationRepositoryRow)
            Dim result As New List(Of TransitAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationRepositoryRow()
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
        ''' Transit accumulation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitAccumulationByPeriod(ByVal countryCode As String) As List(Of TransitAccumulationRepositoryRow)
            Dim result As New List(Of TransitAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationRepositoryRow()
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
        ''' Transit accumulation loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitAccumulationByStatus3(ByVal grossWeightKg As Decimal) As List(Of TransitAccumulationRepositoryRow)
            Dim result As New List(Of TransitAccumulationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, TRANSIT_REF, LINE_COUNT, BROKER_REF, COUNTRY_CODE FROM dbo.TRANSIT_ACCUMULATION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAccumulationRepositoryRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
