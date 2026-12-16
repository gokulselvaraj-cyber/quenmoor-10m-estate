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

    ''' <summary>Reinsurance currency record as stored by the back office.</summary>
    Public Class ReinsuranceCurrencyProcessorRow
        Public Property CurrencyNo As String
        Public Property ReinsuranceRef As String
        Public Property TreatyRef As String
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property Priority As Integer
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property GrossWeightKg As Decimal
        Public Property LineCount As Integer
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Reinsurance currency screens for the nightly close.
    ''' </summary>
    Public Class ReinsuranceCurrencyProcessor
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
        ''' Reinsurance currency reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency validates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency validates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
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
        ''' Reinsurance currency posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyNo2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceCurrencyByKey(ByVal priority As Integer) As List(Of ReinsuranceCurrencyProcessorRow)
            Dim result As New List(Of ReinsuranceCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM dbo.REINSURANCE_CURRENCY WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance currency reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency archives after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceCurrencyByStatus(ByVal insuredName As String) As List(Of ReinsuranceCurrencyProcessorRow)
            Dim result As New List(Of ReinsuranceCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM dbo.REINSURANCE_CURRENCY WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance currency allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceCurrencyByBroker(ByVal updatedTs As DateTime) As List(Of ReinsuranceCurrencyProcessorRow)
            Dim result As New List(Of ReinsuranceCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM dbo.REINSURANCE_CURRENCY WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance currency approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance currency validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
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
        ''' Reinsurance currency recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance currency reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As ReinsuranceCurrencyProcessorRow) As List(Of String)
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
        ''' Reinsurance currency validates when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceCurrencyOpen(ByVal grossWeightKg As Decimal) As List(Of ReinsuranceCurrencyProcessorRow)
            Dim result As New List(Of ReinsuranceCurrencyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM dbo.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCurrencyProcessorRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
