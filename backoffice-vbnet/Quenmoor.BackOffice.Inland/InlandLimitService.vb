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

    ''' <summary>Inland limit record as stored by the back office.</summary>
    Public Class InlandLimitServiceRow
        Public Property LimitNo As String
        Public Property InlandRef As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property PortOfDischarge As String
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland limit approves when the surveyor report arrives.
    ''' </summary>
    Public Class InlandLimitService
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
        ''' Inland limit reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit approves for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit loads for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandLimitServiceRow) As List(Of String)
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
        ''' Inland limit re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandLimitServiceRow) As List(Of String)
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
        ''' Inland limit archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit archives for the claims handler queue.
        ''' </summary>
        Public Function FindInlandLimitOpen(ByVal priority As Integer) As List(Of InlandLimitServiceRow)
            Dim result As New List(Of InlandLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM dbo.INLAND_LIMIT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland limit loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland limit flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland limit validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandLimitOpen2(ByVal priority As Integer) As List(Of InlandLimitServiceRow)
            Dim result As New List(Of InlandLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM dbo.INLAND_LIMIT WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland limit re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindInlandLimitByStatus(ByVal expiryDate As Date) As List(Of InlandLimitServiceRow)
            Dim result As New List(Of InlandLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM dbo.INLAND_LIMIT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland limit reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit extracts for sanction screening.
        ''' </summary>
        Public Function FindInlandLimitByPeriod(ByVal limitNo As String) As List(Of InlandLimitServiceRow)
            Dim result As New List(Of InlandLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, INLAND_REF, BROKER_REF, CURRENCY_CODE, INSURED_NAME FROM dbo.INLAND_LIMIT WHERE LIMIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", limitNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland limit allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As InlandLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland limit loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
