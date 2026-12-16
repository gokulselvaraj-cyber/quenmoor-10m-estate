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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Emea reinsurance journal record as stored by the back office.</summary>
    Public Class EmeaReinsuranceJournalServiceRow
        Public Property JournalNo As String
        Public Property ReinsuranceRef As String
        Public Property CurrencyCode As String
        Public Property Quantity As Integer
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CargoClass As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea reinsurance journal re-rates for sanction screening.
    ''' </summary>
    Public Class EmeaReinsuranceJournalService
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
        ''' Emea reinsurance journal extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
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
        ''' Emea reinsurance journal approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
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
        ''' Emea reinsurance journal extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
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
        ''' Emea reinsurance journal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal validates for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As EmeaReinsuranceJournalServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance journal validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaReinsuranceJournalByPeriod(ByVal netAmount As Decimal) As List(Of EmeaReinsuranceJournalServiceRow)
            Dim result As New List(Of EmeaReinsuranceJournalServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, REINSURANCE_REF, CURRENCY_CODE, QUANTITY, NET_AMOUNT FROM dbo.EMEA_REINSURANCE_JOURNAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceJournalServiceRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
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
