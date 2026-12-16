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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project journal record as stored by the back office.</summary>
    Public Class ProjectJournalRepositoryRow
        Public Property JournalNo As String
        Public Property ProjectRef As String
        Public Property CreatedBy As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property ExpiryDate As Date
        Public Property CargoClass As String
        Public Property PortOfLoading As String
        Public Property ContactEmail As String
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property SumInsured As Decimal
        Public Property CancelledFlag As Boolean
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Project journal screens so finance can reconcile.
    ''' </summary>
    Public Class ProjectJournalRepository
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
        ''' Project journal enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateJournalNo(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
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
        ''' Project journal posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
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
        ''' Project journal reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project journal allocates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectJournalByKey(ByVal cancelledFlag As Boolean) As List(Of ProjectJournalRepositoryRow)
            Dim result As New List(Of ProjectJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM dbo.PROJECT_JOURNAL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project journal reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project journal approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateJournalNo2(ByVal rec As ProjectJournalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.JournalNo) Then
                problems.Add("Journal no is required")
            ElseIf rec.JournalNo.Length > 12 Then
                problems.Add("Journal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project journal screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectJournalByKey2(ByVal ratePct As Decimal) As List(Of ProjectJournalRepositoryRow)
            Dim result As New List(Of ProjectJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM dbo.PROJECT_JOURNAL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project journal re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectJournalByPeriod(ByVal countryCode As String) As List(Of ProjectJournalRepositoryRow)
            Dim result As New List(Of ProjectJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM dbo.PROJECT_JOURNAL WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project journal reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectJournalByKey3(ByVal brokerRef As String) As List(Of ProjectJournalRepositoryRow)
            Dim result As New List(Of ProjectJournalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT JOURNAL_NO, PROJECT_REF, CREATED_BY, NET_AMOUNT, REMARKS FROM dbo.PROJECT_JOURNAL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectJournalRepositoryRow()
                            rec.JournalNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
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
