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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine ledger record as stored by the back office.</summary>
    Public Class MarineLedgerProcessorRow
        Public Property LedgerNo As String
        Public Property MarineRef As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property CreatedBy As String
        Public Property UpdatedTs As DateTime
        Public Property TreatyRef As String
        Public Property Priority As Integer
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property StatusCode As String
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Marine ledger reports on for the nightly close.
    ''' </summary>
    Public Class MarineLedgerProcessor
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
        ''' Marine ledger loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger extracts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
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
        ''' Marine ledger allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger archives for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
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
        ''' Marine ledger extracts for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As MarineLedgerProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine ledger recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineLedgerByStatus(ByVal priority As Integer) As List(Of MarineLedgerProcessorRow)
            Dim result As New List(Of MarineLedgerProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM dbo.MARINE_LEDGER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineLedgerProcessorRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
