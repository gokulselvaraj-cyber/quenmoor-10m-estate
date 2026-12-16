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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Emea inland reconciliation record as stored by the back office.</summary>
    Public Class EmeaInlandReconciliationServiceRow
        Public Property ReconciliationNo As String
        Public Property InlandRef As String
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property BrokerRef As String
        Public Property PortOfLoading As String
        Public Property InsuredName As String
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea inland reconciliation enriches for the monthly bordereau.
    ''' </summary>
    Public Class EmeaInlandReconciliationService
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
        ''' Emea inland reconciliation loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation loads for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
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
        ''' Emea inland reconciliation enriches for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaInlandReconciliationByKey(ByVal brokerRef As String) As List(Of EmeaInlandReconciliationServiceRow)
            Dim result As New List(Of EmeaInlandReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, INLAND_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, SURVEYOR_REF FROM dbo.EMEA_INLAND_RECONCILIATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland reconciliation reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland reconciliation extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland reconciliation reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaInlandReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland reconciliation extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland reconciliation allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaInlandReconciliationByPeriod(ByVal portOfLoading As String) As List(Of EmeaInlandReconciliationServiceRow)
            Dim result As New List(Of EmeaInlandReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, INLAND_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, SURVEYOR_REF FROM dbo.EMEA_INLAND_RECONCILIATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland reconciliation enriches for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandReconciliationByKey2(ByVal grossWeightKg As Decimal) As List(Of EmeaInlandReconciliationServiceRow)
            Dim result As New List(Of EmeaInlandReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, INLAND_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, SURVEYOR_REF FROM dbo.EMEA_INLAND_RECONCILIATION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
