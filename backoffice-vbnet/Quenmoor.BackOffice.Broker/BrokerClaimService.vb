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

    ''' <summary>Broker claim record as stored by the back office.</summary>
    Public Class BrokerClaimServiceRow
        Public Property ClaimNo As String
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property GrossAmount As Decimal
        Public Property VoyageRef As String
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property EffectiveDate As Date
        Public Property PerilCode As String
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property CurrencyCode As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Broker claim reports on for sanction screening.
    ''' </summary>
    Public Class BrokerClaimService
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
        ''' Broker claim allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerClaimServiceRow) As List(Of String)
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
        ''' Broker claim reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerClaimServiceRow) As List(Of String)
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
        ''' Broker claim re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As BrokerClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker claim reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerClaimServiceRow) As List(Of String)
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
        ''' Broker claim posts for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerClaimByBroker(ByVal statusCode As String) As List(Of BrokerClaimServiceRow)
            Dim result As New List(Of BrokerClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, BROKER_REF, STATUS_CODE, SUM_INSURED, GROSS_AMOUNT FROM dbo.BROKER_CLAIM WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker claim re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As BrokerClaimServiceRow) As List(Of String)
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
        ''' Broker claim screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker claim allocates for the nightly close.
        ''' </summary>
        Public Function FindBrokerClaimByBroker2(ByVal currencyCode As String) As List(Of BrokerClaimServiceRow)
            Dim result As New List(Of BrokerClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, BROKER_REF, STATUS_CODE, SUM_INSURED, GROSS_AMOUNT FROM dbo.BROKER_CLAIM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker claim posts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker claim archives for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerClaimOpen(ByVal currencyCode As String) As List(Of BrokerClaimServiceRow)
            Dim result As New List(Of BrokerClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, BROKER_REF, STATUS_CODE, SUM_INSURED, GROSS_AMOUNT FROM dbo.BROKER_CLAIM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker claim approves for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As BrokerClaimServiceRow) As List(Of String)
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
        ''' Broker claim posts for sanction screening.
        ''' </summary>
        Public Function FindBrokerClaimByStatus(ByVal grossAmount As Decimal) As List(Of BrokerClaimServiceRow)
            Dim result As New List(Of BrokerClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, BROKER_REF, STATUS_CODE, SUM_INSURED, GROSS_AMOUNT FROM dbo.BROKER_CLAIM WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
