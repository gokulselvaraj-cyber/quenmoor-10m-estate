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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Emea broker coverage record as stored by the back office.</summary>
    Public Class EmeaBrokerCoverageServiceRow
        Public Property CoverageNo As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property ReserveAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property PortOfDischarge As String
        Public Property SurveyorRef As String
        Public Property Remarks As String
        Public Property StatusCode As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea broker coverage flags once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaBrokerCoverageService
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
        ''' Emea broker coverage archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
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
        ''' Emea broker coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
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
        ''' Emea broker coverage allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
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
        ''' Emea broker coverage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage loads so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea broker coverage reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaBrokerCoverageByKey(ByVal statusCode As String) As List(Of EmeaBrokerCoverageServiceRow)
            Dim result As New List(Of EmeaBrokerCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, BROKER_REF, TAX_AMOUNT, CREATED_TS, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_COVERAGE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCoverageServiceRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker coverage enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaBrokerCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker coverage allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaBrokerCoverageByPeriod(ByVal remarks As String) As List(Of EmeaBrokerCoverageServiceRow)
            Dim result As New List(Of EmeaBrokerCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, BROKER_REF, TAX_AMOUNT, CREATED_TS, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_COVERAGE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCoverageServiceRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker coverage screens so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaBrokerCoverageByKey2(ByVal createdTs As DateTime) As List(Of EmeaBrokerCoverageServiceRow)
            Dim result As New List(Of EmeaBrokerCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, BROKER_REF, TAX_AMOUNT, CREATED_TS, RESERVE_AMOUNT FROM dbo.EMEA_BROKER_COVERAGE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerCoverageServiceRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
