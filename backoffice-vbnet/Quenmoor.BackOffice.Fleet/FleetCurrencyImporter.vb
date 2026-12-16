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

    ''' <summary>Fleet currency record as stored by the back office.</summary>
    Public Class FleetCurrencyImporterRow
        Public Property CurrencyNo As String
        Public Property FleetRef As String
        Public Property CurrencyCode As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property CreatedBy As String
        Public Property StatusCode As String
        Public Property TreatyRef As String
        Public Property Quantity As Integer
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Fleet currency reports on for the quarter-end accrual.
    ''' </summary>
    Public Class FleetCurrencyImporter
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
        ''' Fleet currency reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency loads for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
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
        ''' Fleet currency reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetCurrencyByKey(ByVal statusCode As String) As List(Of FleetCurrencyImporterRow)
            Dim result As New List(Of FleetCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, FLEET_REF, CURRENCY_CODE, CREATED_TS, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_CURRENCY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet currency validates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetCurrencyByStatus(ByVal treatyRef As String) As List(Of FleetCurrencyImporterRow)
            Dim result As New List(Of FleetCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, FLEET_REF, CURRENCY_CODE, CREATED_TS, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_CURRENCY WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet currency recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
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
        ''' Fleet currency allocates once the treaty year rolls over.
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
        ''' Fleet currency validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyNo2(ByVal rec As FleetCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet currency reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetCurrencyByKey2(ByVal currencyNo As String) As List(Of FleetCurrencyImporterRow)
            Dim result As New List(Of FleetCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, FLEET_REF, CURRENCY_CODE, CREATED_TS, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_CURRENCY WHERE CURRENCY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet currency enriches so finance can reconcile.
        ''' </summary>
        Public Function FindFleetCurrencyOpen(ByVal currencyCode As String) As List(Of FleetCurrencyImporterRow)
            Dim result As New List(Of FleetCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, FLEET_REF, CURRENCY_CODE, CREATED_TS, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_CURRENCY WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
