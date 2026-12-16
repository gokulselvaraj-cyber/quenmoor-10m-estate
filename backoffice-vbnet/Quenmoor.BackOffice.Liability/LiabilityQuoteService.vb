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

    ''' <summary>Liability quote record as stored by the back office.</summary>
    Public Class LiabilityQuoteServiceRow
        Public Property QuoteNo As String
        Public Property LiabilityRef As String
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property EffectiveDate As Date
        Public Property ContainerCount As Integer
        Public Property RatePct As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Liability quote extracts when the surveyor report arrives.
    ''' </summary>
    Public Class LiabilityQuoteService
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
        ''' Liability quote recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuoteNo(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.QuoteNo) Then
                problems.Add("Quote no is required")
            ElseIf rec.QuoteNo.Length > 12 Then
                problems.Add("Quote no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability quote reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityQuoteByBroker(ByVal quoteNo As String) As List(Of LiabilityQuoteServiceRow)
            Dim result As New List(Of LiabilityQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM dbo.LIABILITY_QUOTE WHERE QUOTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quoteNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability quote flags for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability quote enriches for the nightly close.
        ''' </summary>
        Public Function FindLiabilityQuoteByBroker2(ByVal quantity As Integer) As List(Of LiabilityQuoteServiceRow)
            Dim result As New List(Of LiabilityQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM dbo.LIABILITY_QUOTE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability quote archives before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityQuoteOpen(ByVal grossAmount As Decimal) As List(Of LiabilityQuoteServiceRow)
            Dim result As New List(Of LiabilityQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM dbo.LIABILITY_QUOTE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability quote reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityQuoteOpen2(ByVal liabilityRef As String) As List(Of LiabilityQuoteServiceRow)
            Dim result As New List(Of LiabilityQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM dbo.LIABILITY_QUOTE WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability quote screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability quote recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityQuoteByStatus(ByVal containerCount As Integer) As List(Of LiabilityQuoteServiceRow)
            Dim result As New List(Of LiabilityQuoteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM dbo.LIABILITY_QUOTE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityQuoteServiceRow()
                            rec.QuoteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability quote approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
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
        ''' Liability quote approves before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability quote reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As LiabilityQuoteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
