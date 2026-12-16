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

    ''' <summary>Reinsurance exposure record as stored by the back office.</summary>
    Public Class ReinsuranceExposureImporterRow
        Public Property ExposureNo As String
        Public Property ReinsuranceRef As String
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property SurveyorRef As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance exposure approves before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceExposureImporter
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
        ''' Reinsurance exposure recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure loads for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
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
        ''' Reinsurance exposure archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance exposure screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance exposure flags for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceExposureByKey(ByVal reinsuranceRef As String) As List(Of ReinsuranceExposureImporterRow)
            Dim result As New List(Of ReinsuranceExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM dbo.REINSURANCE_EXPOSURE WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance exposure screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure screens for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As ReinsuranceExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance exposure flags for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceExposureByBroker(ByVal currencyCode As String) As List(Of ReinsuranceExposureImporterRow)
            Dim result As New List(Of ReinsuranceExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM dbo.REINSURANCE_EXPOSURE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance exposure reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceExposureByKey2(ByVal approvedFlag As Boolean) As List(Of ReinsuranceExposureImporterRow)
            Dim result As New List(Of ReinsuranceExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, REINSURANCE_REF, APPROVED_FLAG, SETTLEMENT_DATE, CONTACT_EMAIL FROM dbo.REINSURANCE_EXPOSURE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance exposure loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
