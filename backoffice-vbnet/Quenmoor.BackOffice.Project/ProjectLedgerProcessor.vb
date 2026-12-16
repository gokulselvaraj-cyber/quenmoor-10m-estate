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

    ''' <summary>Project ledger record as stored by the back office.</summary>
    Public Class ProjectLedgerProcessorRow
        Public Property LedgerNo As String
        Public Property ProjectRef As String
        Public Property CurrencyCode As String
        Public Property CargoClass As String
        Public Property EffectiveDate As Date
        Public Property LineCount As Integer
        Public Property SumInsured As Decimal
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property VoyageRef As String
        Public Property CreatedBy As String
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Project ledger loads when the surveyor report arrives.
    ''' </summary>
    Public Class ProjectLedgerProcessor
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
        ''' Project ledger re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger approves for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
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
        ''' Project ledger extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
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
        ''' Project ledger flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project ledger validates for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectLedgerOpen(ByVal projectRef As String) As List(Of ProjectLedgerProcessorRow)
            Dim result As New List(Of ProjectLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM dbo.PROJECT_LEDGER WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project ledger archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectLedgerByStatus(ByVal cancelledFlag As Boolean) As List(Of ProjectLedgerProcessorRow)
            Dim result As New List(Of ProjectLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM dbo.PROJECT_LEDGER WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project ledger reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectLedgerByPeriod(ByVal currencyCode As String) As List(Of ProjectLedgerProcessorRow)
            Dim result As New List(Of ProjectLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM dbo.PROJECT_LEDGER WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project ledger posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectLedgerByPeriod2(ByVal voyageRef As String) As List(Of ProjectLedgerProcessorRow)
            Dim result As New List(Of ProjectLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, PROJECT_REF, CURRENCY_CODE, CARGO_CLASS, EFFECTIVE_DATE FROM dbo.PROJECT_LEDGER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
