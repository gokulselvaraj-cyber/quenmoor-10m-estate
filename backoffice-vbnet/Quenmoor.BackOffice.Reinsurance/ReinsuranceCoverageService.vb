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

    ''' <summary>Reinsurance coverage record as stored by the back office.</summary>
    Public Class ReinsuranceCoverageServiceRow
        Public Property CoverageNo As String
        Public Property ReinsuranceRef As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property CurrencyCode As String
        Public Property SettlementDate As Date
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Reinsurance coverage screens ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceCoverageService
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
        ''' Reinsurance coverage screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage loads for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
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
        ''' Reinsurance coverage enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1999, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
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
        ''' Reinsurance coverage re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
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
        ''' Reinsurance coverage validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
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
        ''' Reinsurance coverage reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance coverage recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance coverage archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceCoverageByStatus(ByVal settlementDate As Date) As List(Of ReinsuranceCoverageServiceRow)
            Dim result As New List(Of ReinsuranceCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.REINSURANCE_COVERAGE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCoverageServiceRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance coverage reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef3(ByVal rec As ReinsuranceCoverageServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance coverage allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance coverage validates for sanction screening.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance coverage re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceCoverageByBroker(ByVal currencyCode As String) As List(Of ReinsuranceCoverageServiceRow)
            Dim result As New List(Of ReinsuranceCoverageServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, REINSURANCE_REF, APPROVED_FLAG, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.REINSURANCE_COVERAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCoverageServiceRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
