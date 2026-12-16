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

    ''' <summary>Liability ledger record as stored by the back office.</summary>
    Public Class LiabilityLedgerServiceRow
        Public Property LedgerNo As String
        Public Property LiabilityRef As String
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property DeductibleAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability ledger extracts ahead of the audit cut-off.
    ''' </summary>
    Public Class LiabilityLedgerService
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
        ''' Liability ledger enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger archives for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger posts for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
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
        ''' Liability ledger recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityLedgerServiceRow) As List(Of String)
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
        ''' Liability ledger reconciles when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability ledger posts for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityLedgerByStatus(ByVal expiryDate As Date) As List(Of LiabilityLedgerServiceRow)
            Dim result As New List(Of LiabilityLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability ledger reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityLedgerByStatus2(ByVal countryCode As String) As List(Of LiabilityLedgerServiceRow)
            Dim result As New List(Of LiabilityLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability ledger enriches for the nightly close.
        ''' </summary>
        Public Function FindLiabilityLedgerOpen(ByVal remarks As String) As List(Of LiabilityLedgerServiceRow)
            Dim result As New List(Of LiabilityLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
