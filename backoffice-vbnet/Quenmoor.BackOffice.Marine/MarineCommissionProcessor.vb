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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine commission record as stored by the back office.</summary>
    Public Class MarineCommissionProcessorRow
        Public Property CommissionNo As String
        Public Property MarineRef As String
        Public Property PortOfDischarge As String
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property CountryCode As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Marine commission reports on for the claims handler queue.
    ''' </summary>
    Public Class MarineCommissionProcessor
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
        ''' Marine commission extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission enriches for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission enriches for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission validates for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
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
        ''' Marine commission posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission posts for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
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
        ''' Marine commission reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission loads for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineCommissionOpen(ByVal countryCode As String) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine commission posts so finance can reconcile.
        ''' </summary>
        Public Function FindMarineCommissionByBroker(ByVal contactEmail As String) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine commission validates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine commission loads for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission re-rates for sanction screening.
        ''' </summary>
        Public Function FindMarineCommissionByKey(ByVal countryCode As String) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine commission reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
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
        ''' Marine commission recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineCommissionByKey2(ByVal netAmount As Decimal) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine commission reverses so finance can reconcile.
        ''' </summary>
        Public Function FindMarineCommissionByPeriod(ByVal sumInsured As Decimal) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine commission reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As MarineCommissionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine commission flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine commission posts for sanction screening.
        ''' </summary>
        Public Function FindMarineCommissionByStatus(ByVal countryCode As String) As List(Of MarineCommissionProcessorRow)
            Dim result As New List(Of MarineCommissionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, MARINE_REF, PORT_OF_DISCHARGE, STATUS_CODE, NET_AMOUNT FROM dbo.MARINE_COMMISSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineCommissionProcessorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
