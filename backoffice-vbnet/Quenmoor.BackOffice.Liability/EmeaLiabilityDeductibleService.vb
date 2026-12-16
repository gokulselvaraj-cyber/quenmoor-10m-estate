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

    ''' <summary>Emea liability deductible record as stored by the back office.</summary>
    Public Class EmeaLiabilityDeductibleServiceRow
        Public Property DeductibleNo As String
        Public Property LiabilityRef As String
        Public Property Remarks As String
        Public Property ExpiryDate As Date
        Public Property Priority As Integer
        Public Property Quantity As Integer
        Public Property VoyageRef As String
        Public Property SumInsured As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CountryCode As String
        Public Property CurrencyCode As String
        Public Property PortOfDischarge As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea liability deductible re-rates when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaLiabilityDeductibleService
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
        ''' Emea liability deductible validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible archives for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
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
        ''' Emea liability deductible validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability deductible enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaLiabilityDeductibleByBroker(ByVal expiryDate As Date) As List(Of EmeaLiabilityDeductibleServiceRow)
            Dim result As New List(Of EmeaLiabilityDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, REMARKS, EXPIRY_DATE, PRIORITY FROM dbo.EMEA_LIABILITY_DEDUCTIBLE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability deductible posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability deductible allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability deductible reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea liability deductible reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaLiabilityDeductibleServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability deductible extracts so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaLiabilityDeductibleByKey(ByVal countryCode As String) As List(Of EmeaLiabilityDeductibleServiceRow)
            Dim result As New List(Of EmeaLiabilityDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, REMARKS, EXPIRY_DATE, PRIORITY FROM dbo.EMEA_LIABILITY_DEDUCTIBLE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability deductible extracts for the nightly close.
        ''' </summary>
        Public Function FindEmeaLiabilityDeductibleOpen(ByVal currencyCode As String) As List(Of EmeaLiabilityDeductibleServiceRow)
            Dim result As New List(Of EmeaLiabilityDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, REMARKS, EXPIRY_DATE, PRIORITY FROM dbo.EMEA_LIABILITY_DEDUCTIBLE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability deductible loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityDeductibleByKey2(ByVal voyageRef As String) As List(Of EmeaLiabilityDeductibleServiceRow)
            Dim result As New List(Of EmeaLiabilityDeductibleServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, LIABILITY_REF, REMARKS, EXPIRY_DATE, PRIORITY FROM dbo.EMEA_LIABILITY_DEDUCTIBLE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityDeductibleServiceRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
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
