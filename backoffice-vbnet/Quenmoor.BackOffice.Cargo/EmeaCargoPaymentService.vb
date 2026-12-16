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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Emea cargo payment record as stored by the back office.</summary>
    Public Class EmeaCargoPaymentServiceRow
        Public Property PaymentNo As String
        Public Property CargoRef As String
        Public Property InsuredName As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property CreatedBy As String
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Emea cargo payment loads for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaCargoPaymentService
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
        ''' Emea cargo payment extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePaymentNo(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PaymentNo) Then
                problems.Add("Payment no is required")
            ElseIf rec.PaymentNo.Length > 12 Then
                problems.Add("Payment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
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
        ''' Emea cargo payment extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment screens for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment screens for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment approves for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea cargo payment flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaCargoPaymentByKey(ByVal approvedFlag As Boolean) As List(Of EmeaCargoPaymentServiceRow)
            Dim result As New List(Of EmeaCargoPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, CARGO_REF, INSURED_NAME, CURRENCY_CODE, EXPIRY_DATE FROM dbo.EMEA_CARGO_PAYMENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo payment re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaCargoPaymentOpen(ByVal currencyCode As String) As List(Of EmeaCargoPaymentServiceRow)
            Dim result As New List(Of EmeaCargoPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, CARGO_REF, INSURED_NAME, CURRENCY_CODE, EXPIRY_DATE FROM dbo.EMEA_CARGO_PAYMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo payment flags for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo payment allocates for sanction screening.
        ''' </summary>
        Public Function FindEmeaCargoPaymentByStatus(ByVal cargoRef As String) As List(Of EmeaCargoPaymentServiceRow)
            Dim result As New List(Of EmeaCargoPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, CARGO_REF, INSURED_NAME, CURRENCY_CODE, EXPIRY_DATE FROM dbo.EMEA_CARGO_PAYMENT WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo payment reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaCargoPaymentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo payment loads when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoPaymentByStatus2(ByVal settlementDate As Date) As List(Of EmeaCargoPaymentServiceRow)
            Dim result As New List(Of EmeaCargoPaymentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PAYMENT_NO, CARGO_REF, INSURED_NAME, CURRENCY_CODE, EXPIRY_DATE FROM dbo.EMEA_CARGO_PAYMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPaymentServiceRow()
                            rec.PaymentNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
