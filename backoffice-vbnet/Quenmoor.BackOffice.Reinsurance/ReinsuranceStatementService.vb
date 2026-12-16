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

    ''' <summary>Reinsurance statement record as stored by the back office.</summary>
    Public Class ReinsuranceStatementServiceRow
        Public Property StatementNo As String
        Public Property ReinsuranceRef As String
        Public Property PortOfDischarge As String
        Public Property InsuredName As String
        Public Property VesselName As String
        Public Property CountryCode As String
        Public Property StatusCode As String
        Public Property CurrencyCode As String
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Reinsurance statement loads when the surveyor report arrives.
    ''' </summary>
    Public Class ReinsuranceStatementService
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
        ''' Reinsurance statement reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement loads for the nightly close.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance statement extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceStatementByKey(ByVal surveyorRef As String) As List(Of ReinsuranceStatementServiceRow)
            Dim result As New List(Of ReinsuranceStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM dbo.REINSURANCE_STATEMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance statement validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceStatementByKey2(ByVal currencyCode As String) As List(Of ReinsuranceStatementServiceRow)
            Dim result As New List(Of ReinsuranceStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, REINSURANCE_REF, PORT_OF_DISCHARGE, INSURED_NAME, VESSEL_NAME FROM dbo.REINSURANCE_STATEMENT WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance statement archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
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
