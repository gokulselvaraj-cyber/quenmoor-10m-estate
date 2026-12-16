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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull cancellation record as stored by the back office.</summary>
    Public Class HullCancellationRepositoryRow
        Public Property CancellationNo As String
        Public Property HullRef As String
        Public Property ContactEmail As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Hull cancellation re-rates for the monthly bordereau.
    ''' </summary>
    Public Class HullCancellationRepository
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
        ''' Hull cancellation allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull cancellation loads for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As HullCancellationRepositoryRow) As List(Of String)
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
        ''' Hull cancellation reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindHullCancellationByPeriod(ByVal ratePct As Decimal) As List(Of HullCancellationRepositoryRow)
            Dim result As New List(Of HullCancellationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM dbo.HULL_CANCELLATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCancellationRepositoryRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull cancellation allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
