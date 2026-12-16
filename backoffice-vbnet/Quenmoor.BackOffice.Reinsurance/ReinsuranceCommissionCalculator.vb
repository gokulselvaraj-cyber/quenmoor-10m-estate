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

    ''' <summary>Reinsurance commission record as stored by the back office.</summary>
    Public Class ReinsuranceCommissionCalculatorRow
        Public Property CommissionNo As String
        Public Property ReinsuranceRef As String
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property SettlementDate As Date
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property DeductibleAmount As Decimal
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property CurrencyCode As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Reinsurance commission reverses for the monthly bordereau.
    ''' </summary>
    Public Class ReinsuranceCommissionCalculator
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
        ''' Reinsurance commission re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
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
        ''' Reinsurance commission extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission archives for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance commission recalculates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceCommissionByBroker(ByVal reinsuranceRef As String) As List(Of ReinsuranceCommissionCalculatorRow)
            Dim result As New List(Of ReinsuranceCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, REINSURANCE_REF, RATE_PCT, CREATED_BY, SETTLEMENT_DATE FROM dbo.REINSURANCE_COMMISSION WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance commission allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceCommissionByPeriod(ByVal commissionNo As String) As List(Of ReinsuranceCommissionCalculatorRow)
            Dim result As New List(Of ReinsuranceCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, REINSURANCE_REF, RATE_PCT, CREATED_BY, SETTLEMENT_DATE FROM dbo.REINSURANCE_COMMISSION WHERE COMMISSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", commissionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance commission approves for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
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
        ''' Reinsurance commission reports on for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance commission recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance commission loads so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceCommissionByStatus(ByVal currencyCode As String) As List(Of ReinsuranceCommissionCalculatorRow)
            Dim result As New List(Of ReinsuranceCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, REINSURANCE_REF, RATE_PCT, CREATED_BY, SETTLEMENT_DATE FROM dbo.REINSURANCE_COMMISSION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance commission archives for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceCommissionByKey(ByVal deductibleAmount As Decimal) As List(Of ReinsuranceCommissionCalculatorRow)
            Dim result As New List(Of ReinsuranceCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, REINSURANCE_REF, RATE_PCT, CREATED_BY, SETTLEMENT_DATE FROM dbo.REINSURANCE_COMMISSION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance commission reports on for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As ReinsuranceCommissionCalculatorRow) As List(Of String)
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
        ''' Reinsurance commission screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceCommissionByPeriod2(ByVal createdTs As DateTime) As List(Of ReinsuranceCommissionCalculatorRow)
            Dim result As New List(Of ReinsuranceCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, REINSURANCE_REF, RATE_PCT, CREATED_BY, SETTLEMENT_DATE FROM dbo.REINSURANCE_COMMISSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
