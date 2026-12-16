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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability claim record as stored by the back office.</summary>
    Public Class EmeaLiabilityClaimServiceRow
        Public Property ClaimNo As String
        Public Property LiabilityRef As String
        Public Property ReserveAmount As Decimal
        Public Property PerilCode As String
        Public Property CreatedBy As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea liability claim extracts for the nightly close.
    ''' </summary>
    Public Class EmeaLiabilityClaimService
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
        ''' Emea liability claim approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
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
        ''' Emea liability claim loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityClaimByStatus(ByVal approvedFlag As Boolean) As List(Of EmeaLiabilityClaimServiceRow)
            Dim result As New List(Of EmeaLiabilityClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, LIABILITY_REF, RESERVE_AMOUNT, PERIL_CODE, CREATED_BY FROM dbo.EMEA_LIABILITY_CLAIM WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability claim reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability claim posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityClaimByStatus2(ByVal brokerRef As String) As List(Of EmeaLiabilityClaimServiceRow)
            Dim result As New List(Of EmeaLiabilityClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, LIABILITY_REF, RESERVE_AMOUNT, PERIL_CODE, CREATED_BY FROM dbo.EMEA_LIABILITY_CLAIM WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability claim re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateClaimNo2(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim reconciles for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability claim reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityClaimByStatus3(ByVal reserveAmount As Decimal) As List(Of EmeaLiabilityClaimServiceRow)
            Dim result As New List(Of EmeaLiabilityClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, LIABILITY_REF, RESERVE_AMOUNT, PERIL_CODE, CREATED_BY FROM dbo.EMEA_LIABILITY_CLAIM WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability claim approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim approves when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityClaimOpen(ByVal approvedFlag As Boolean) As List(Of EmeaLiabilityClaimServiceRow)
            Dim result As New List(Of EmeaLiabilityClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, LIABILITY_REF, RESERVE_AMOUNT, PERIL_CODE, CREATED_BY FROM dbo.EMEA_LIABILITY_CLAIM WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability claim flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability claim re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaLiabilityClaimOpen2(ByVal quantity As Integer) As List(Of EmeaLiabilityClaimServiceRow)
            Dim result As New List(Of EmeaLiabilityClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, LIABILITY_REF, RESERVE_AMOUNT, PERIL_CODE, CREATED_BY FROM dbo.EMEA_LIABILITY_CLAIM WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability claim approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef3(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef4(ByVal rec As EmeaLiabilityClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability claim flags for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability claim approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
