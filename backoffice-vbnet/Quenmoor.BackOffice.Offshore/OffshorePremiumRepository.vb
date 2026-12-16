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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore premium record as stored by the back office.</summary>
    Public Class OffshorePremiumRepositoryRow
        Public Property PremiumNo As String
        Public Property OffshoreRef As String
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property CreatedBy As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Offshore premium archives after the broker amends the slip.
    ''' </summary>
    Public Class OffshorePremiumRepository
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
        ''' Offshore premium approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium validates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium flags for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium allocates for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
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
        ''' Offshore premium screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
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
        ''' Offshore premium validates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium reports on once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore premium extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore premium allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore premium re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore premium allocates for sanction screening.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore premium loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshorePremiumByStatus(ByVal grossAmount As Decimal) As List(Of OffshorePremiumRepositoryRow)
            Dim result As New List(Of OffshorePremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM dbo.OFFSHORE_PREMIUM WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore premium reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As OffshorePremiumRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore premium recalculates for the nightly close.
        ''' </summary>
        Public Function FindOffshorePremiumByBroker(ByVal contactEmail As String) As List(Of OffshorePremiumRepositoryRow)
            Dim result As New List(Of OffshorePremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM dbo.OFFSHORE_PREMIUM WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore premium recalculates for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore premium validates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshorePremiumByStatus2(ByVal premiumNo As String) As List(Of OffshorePremiumRepositoryRow)
            Dim result As New List(Of OffshorePremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM dbo.OFFSHORE_PREMIUM WHERE PREMIUM_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", premiumNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore premium extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore premium reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore premium enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshorePremiumByKey(ByVal createdBy As String) As List(Of OffshorePremiumRepositoryRow)
            Dim result As New List(Of OffshorePremiumRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, OFFSHORE_REF, STATUS_CODE, CONTACT_EMAIL, BROKER_REF FROM dbo.OFFSHORE_PREMIUM WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePremiumRepositoryRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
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
