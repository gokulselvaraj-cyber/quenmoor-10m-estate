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

    ''' <summary>Emea transit excess record as stored by the back office.</summary>
    Public Class EmeaTransitExcessServiceRow
        Public Property ExcessNo As String
        Public Property TransitRef As String
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime
        Public Property PortOfDischarge As String
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Emea transit excess approves when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaTransitExcessService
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
        ''' Emea transit excess reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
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
        ''' Emea transit excess flags for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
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
        ''' Emea transit excess allocates for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess screens so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess screens for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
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
        ''' Emea transit excess reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitExcessByStatus(ByVal excessNo As String) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit excess recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaTransitExcessByKey(ByVal excessNo As String) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE EXCESS_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", excessNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit excess allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitExcessByBroker(ByVal sumInsured As Decimal) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit excess screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit excess recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaTransitExcessServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit excess re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitExcessByKey2(ByVal netAmount As Decimal) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit excess re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit excess reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitExcessByStatus2(ByVal taxAmount As Decimal) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit excess flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit excess recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaTransitExcessByKey3(ByVal taxAmount As Decimal) As List(Of EmeaTransitExcessServiceRow)
            Dim result As New List(Of EmeaTransitExcessServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, TRANSIT_REF, NET_AMOUNT, GROSS_AMOUNT, TAX_AMOUNT FROM dbo.EMEA_TRANSIT_EXCESS WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitExcessServiceRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
