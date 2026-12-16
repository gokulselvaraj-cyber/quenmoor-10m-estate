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
    Public Class LiabilityLedgerProcessorRow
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
    ''' Liability ledger reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class LiabilityLedgerProcessor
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
        ''' Liability ledger archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reports on for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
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
        ''' Liability ledger archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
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
        ''' Liability ledger reverses for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityLedgerByStatus(ByVal treatyRef As String) As List(Of LiabilityLedgerProcessorRow)
            Dim result As New List(Of LiabilityLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerProcessorRow()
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
        ''' Liability ledger flags for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityLedgerByStatus2(ByVal ledgerNo As String) As List(Of LiabilityLedgerProcessorRow)
            Dim result As New List(Of LiabilityLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE LEDGER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ledgerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerProcessorRow()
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
        ''' Liability ledger screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityLedgerByKey(ByVal updatedTs As DateTime) As List(Of LiabilityLedgerProcessorRow)
            Dim result As New List(Of LiabilityLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerProcessorRow()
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
        ''' Liability ledger re-rates for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability ledger reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability ledger allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityLedgerByBroker(ByVal liabilityRef As String) As List(Of LiabilityLedgerProcessorRow)
            Dim result As New List(Of LiabilityLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerProcessorRow()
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
        ''' Liability ledger flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityLedgerByStatus3(ByVal deductibleAmount As Decimal) As List(Of LiabilityLedgerProcessorRow)
            Dim result As New List(Of LiabilityLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, LIABILITY_REF, REMARKS, SURVEYOR_REF, EXPIRY_DATE FROM dbo.LIABILITY_LEDGER WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLedgerProcessorRow()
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
        ''' Liability ledger screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLedgerNo2(ByVal rec As LiabilityLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability ledger re-rates once the treaty year rolls over.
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
