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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance lineslip record as stored by the back office.</summary>
    Public Class ReinsuranceLineslipImporterRow
        Public Property LineslipNo As String
        Public Property ReinsuranceRef As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Reinsurance lineslip enriches for the nightly close.
    ''' </summary>
    Public Class ReinsuranceLineslipImporter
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
        ''' Reinsurance lineslip validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip screens for sanction screening.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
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
        ''' Reinsurance lineslip flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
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
        ''' Reinsurance lineslip re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip flags so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceLineslipByKey(ByVal lineCount As Integer) As List(Of ReinsuranceLineslipImporterRow)
            Dim result As New List(Of ReinsuranceLineslipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM dbo.REINSURANCE_LINESLIP WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceLineslipImporterRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance lineslip flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance lineslip screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance lineslip enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode3(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Reinsurance lineslip validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode4(ByVal rec As ReinsuranceLineslipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance lineslip archives when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceLineslipByStatus(ByVal lineslipNo As String) As List(Of ReinsuranceLineslipImporterRow)
            Dim result As New List(Of ReinsuranceLineslipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM dbo.REINSURANCE_LINESLIP WHERE LINESLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineslipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceLineslipImporterRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance lineslip reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceLineslipByPeriod(ByVal surveyorRef As String) As List(Of ReinsuranceLineslipImporterRow)
            Dim result As New List(Of ReinsuranceLineslipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM dbo.REINSURANCE_LINESLIP WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceLineslipImporterRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance lineslip enriches for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceLineslipByBroker(ByVal countryCode As String) As List(Of ReinsuranceLineslipImporterRow)
            Dim result As New List(Of ReinsuranceLineslipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, REINSURANCE_REF, BROKER_REF, TAX_AMOUNT, PRIORITY FROM dbo.REINSURANCE_LINESLIP WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceLineslipImporterRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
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
