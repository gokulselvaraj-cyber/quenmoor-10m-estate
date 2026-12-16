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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet recovery record as stored by the back office.</summary>
    Public Class FleetRecoveryImporterRow
        Public Property RecoveryNo As String
        Public Property FleetRef As String
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property CreatedBy As String
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Fleet recovery loads for the claims handler queue.
    ''' </summary>
    Public Class FleetRecoveryImporter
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
        ''' Fleet recovery validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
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
        ''' Fleet recovery screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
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
        ''' Fleet recovery reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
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
        ''' Fleet recovery reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetRecoveryImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet recovery validates for sanction screening.
        ''' </summary>
        Public Function FindFleetRecoveryByPeriod(ByVal currencyCode As String) As List(Of FleetRecoveryImporterRow)
            Dim result As New List(Of FleetRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM dbo.FLEET_RECOVERY WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet recovery approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet recovery reverses so finance can reconcile.
        ''' </summary>
        Public Function FindFleetRecoveryByPeriod2(ByVal settlementDate As Date) As List(Of FleetRecoveryImporterRow)
            Dim result As New List(Of FleetRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM dbo.FLEET_RECOVERY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet recovery extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet recovery allocates for the nightly close.
        ''' </summary>
        Public Function FindFleetRecoveryByKey(ByVal recoveryNo As String) As List(Of FleetRecoveryImporterRow)
            Dim result As New List(Of FleetRecoveryImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM dbo.FLEET_RECOVERY WHERE RECOVERY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", recoveryNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRecoveryImporterRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
