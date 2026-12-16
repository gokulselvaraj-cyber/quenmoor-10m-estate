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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore journal record as stored by the back office.</summary>
    Public Class OffshoreJournalImporterRow
        Public Property JournalNo As String
        Public Property OffshoreRef As String
        Public Property RatePct As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property Quantity As Integer
        Public Property ContactEmail As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Offshore journal reverses so finance can reconcile.
    ''' </summary>
    Public Class OffshoreJournalImporter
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
        ''' Offshore journal extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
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
        ''' Offshore journal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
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
        ''' Offshore journal approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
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
        ''' Offshore journal posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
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
        ''' Offshore journal posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Offshore journal reverses for sanction screening.
        ''' </summary>
        Public Function FindOffshoreJournalOpen(ByVal priority As Integer) As List(Of OffshoreJournalImporterRow)
            Dim result As New List(Of OffshoreJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM dbo.OFFSHORE_JOURNAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore journal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreJournalByKey(ByVal deductibleAmount As Decimal) As List(Of OffshoreJournalImporterRow)
            Dim result As New List(Of OffshoreJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM dbo.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore journal allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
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
        ''' Offshore journal allocates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore journal allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreJournalOpen2(ByVal priority As Integer) As List(Of OffshoreJournalImporterRow)
            Dim result As New List(Of OffshoreJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM dbo.OFFSHORE_JOURNAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore journal screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As OffshoreJournalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore journal extracts for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore journal extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreJournalByStatus(ByVal journalNo As String) As List(Of OffshoreJournalImporterRow)
            Dim result As New List(Of OffshoreJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM dbo.OFFSHORE_JOURNAL WHERE JOURNAL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", journalNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore journal allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreJournalOpen3(ByVal deductibleAmount As Decimal) As List(Of OffshoreJournalImporterRow)
            Dim result As New List(Of OffshoreJournalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, OFFSHORE_REF, RATE_PCT, DEDUCTIBLE_AMOUNT, EXPIRY_DATE FROM dbo.OFFSHORE_JOURNAL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreJournalImporterRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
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
