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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit quote record as stored by the back office.</summary>
    Public Class EmeaTransitQuoteServiceRow
        Public Property QuoteNo As String
        Public Property TransitRef As String
        Public Property VoyageRef As String
        Public Property CargoClass As String
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Emea transit quote flags so finance can reconcile.
    ''' </summary>
    Public Class EmeaTransitQuoteService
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
        ''' Emea transit quote loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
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
        ''' Emea transit quote loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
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
        ''' Emea transit quote recalculates for the nightly close.
        ''' </summary>
        Public Function FindEmeaTransitQuoteOpen(ByVal voyageRef As String) As List(Of EmeaTransitQuoteServiceRow)
            Dim result As New List(Of EmeaTransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, VOYAGE_REF, CARGO_CLASS, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_QUOTE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit quote posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitQuoteByStatus(ByVal quantity As Integer) As List(Of EmeaTransitQuoteServiceRow)
            Dim result As New List(Of EmeaTransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, VOYAGE_REF, CARGO_CLASS, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_QUOTE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit quote loads for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit quote approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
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
        ''' Emea transit quote reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As EmeaTransitQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit quote flags for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit quote allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit quote reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaTransitQuoteByBroker(ByVal priority As Integer) As List(Of EmeaTransitQuoteServiceRow)
            Dim result As New List(Of EmeaTransitQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, TRANSIT_REF, VOYAGE_REF, CARGO_CLASS, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_QUOTE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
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
