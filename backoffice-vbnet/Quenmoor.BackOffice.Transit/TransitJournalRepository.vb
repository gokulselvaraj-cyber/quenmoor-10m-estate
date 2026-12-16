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

    ''' <summary>Transit journal record as stored by the back office.</summary>
    Public Class TransitJournalRepositoryRow
        Public Property JournalNo As String
        Public Property TransitRef As String
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property SurveyorRef As String
        Public Property DeductibleAmount As Decimal
        Public Property Quantity As Integer
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Transit journal reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class TransitJournalRepository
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
        ''' Transit journal allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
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
        ''' Transit journal approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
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
        ''' Transit journal reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal approves for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit journal recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitJournalByPeriod(ByVal insuredName As String) As List(Of TransitJournalRepositoryRow)
            Dim result As New List(Of TransitJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM dbo.TRANSIT_JOURNAL WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit journal screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit journal reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitJournalByPeriod2(ByVal quantity As Integer) As List(Of TransitJournalRepositoryRow)
            Dim result As New List(Of TransitJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM dbo.TRANSIT_JOURNAL WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit journal loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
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
        ''' Transit journal validates for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit journal loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount3(ByVal rec As TransitJournalRepositoryRow) As List(Of String)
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
        ''' Transit journal loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitJournalByKey(ByVal transitRef As String) As List(Of TransitJournalRepositoryRow)
            Dim result As New List(Of TransitJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM dbo.TRANSIT_JOURNAL WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit journal recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitJournalByKey2(ByVal surveyorRef As String) As List(Of TransitJournalRepositoryRow)
            Dim result As New List(Of TransitJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM dbo.TRANSIT_JOURNAL WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit journal validates after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitJournalOpen(ByVal transitRef As String) As List(Of TransitJournalRepositoryRow)
            Dim result As New List(Of TransitJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, TRANSIT_REF, SETTLEMENT_DATE, INSURED_NAME, REMARKS FROM dbo.TRANSIT_JOURNAL WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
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
