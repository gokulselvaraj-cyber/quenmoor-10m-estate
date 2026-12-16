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

    ''' <summary>Inland treaty record as stored by the back office.</summary>
    Public Class InlandTreatyProcessorRow
        Public Property TreatyNo As String
        Public Property InlandRef As String
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Inland treaty loads so finance can reconcile.
    ''' </summary>
    Public Class InlandTreatyProcessor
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
        ''' Inland treaty validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty approves for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty screens for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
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
        ''' Inland treaty archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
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
        ''' Inland treaty archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty posts for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyNo2(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland treaty reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindInlandTreatyByBroker(ByVal reserveAmount As Decimal) As List(Of InlandTreatyProcessorRow)
            Dim result As New List(Of InlandTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, COUNTRY_CODE, TAX_AMOUNT, CONTAINER_COUNT FROM dbo.INLAND_TREATY WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland treaty screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandTreatyByKey(ByVal inlandRef As String) As List(Of InlandTreatyProcessorRow)
            Dim result As New List(Of InlandTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, COUNTRY_CODE, TAX_AMOUNT, CONTAINER_COUNT FROM dbo.INLAND_TREATY WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland treaty screens when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland treaty flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland treaty archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland treaty reverses so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland treaty loads so finance can reconcile.
        ''' </summary>
        Public Function FindInlandTreatyByKey2(ByVal treatyNo As String) As List(Of InlandTreatyProcessorRow)
            Dim result As New List(Of InlandTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, COUNTRY_CODE, TAX_AMOUNT, CONTAINER_COUNT FROM dbo.INLAND_TREATY WHERE TREATY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland treaty screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland treaty flags after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandTreatyByKey3(ByVal countryCode As String) As List(Of InlandTreatyProcessorRow)
            Dim result As New List(Of InlandTreatyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, INLAND_REF, COUNTRY_CODE, TAX_AMOUNT, CONTAINER_COUNT FROM dbo.INLAND_TREATY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandTreatyProcessorRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland treaty reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As InlandTreatyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
