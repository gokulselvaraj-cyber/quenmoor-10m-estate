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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland condition record as stored by the back office.</summary>
    Public Class InlandConditionProcessorRow
        Public Property ConditionNo As String
        Public Property InlandRef As String
        Public Property Priority As Integer
        Public Property LienFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property StatusCode As String
        Public Property ExpiryDate As Date
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Inland condition flags for the quarter-end accrual.
    ''' </summary>
    Public Class InlandConditionProcessor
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
        ''' Inland condition reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandConditionProcessorRow) As List(Of String)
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
        ''' Inland condition screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandConditionProcessorRow) As List(Of String)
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
        ''' Inland condition reports on for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition re-rates for sanction screening.
        ''' </summary>
        Public Function FindInlandConditionOpen(ByVal statusCode As String) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateConditionNo2(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition flags for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland condition validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland condition posts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland condition approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland condition allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandConditionByKey(ByVal priority As Integer) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandConditionByKey2(ByVal inlandRef As String) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateConditionNo3(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandConditionByPeriod(ByVal grossAmount As Decimal) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandConditionByBroker(ByVal settlementDate As Date) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland condition loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandConditionByPeriod2(ByVal grossWeightKg As Decimal) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland condition loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As InlandConditionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland condition posts after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandConditionByPeriod3(ByVal countryCode As String) As List(Of InlandConditionProcessorRow)
            Dim result As New List(Of InlandConditionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, PRIORITY, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_CONDITION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandConditionProcessorRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
