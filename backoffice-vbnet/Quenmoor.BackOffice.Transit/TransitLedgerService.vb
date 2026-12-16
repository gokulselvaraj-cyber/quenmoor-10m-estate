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

    ''' <summary>Transit ledger record as stored by the back office.</summary>
    Public Class TransitLedgerServiceRow
        Public Property LedgerNo As String
        Public Property TransitRef As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property PortOfDischarge As String
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property Priority As Integer
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Transit ledger archives for the nightly close.
    ''' </summary>
    Public Class TransitLedgerService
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
        ''' Transit ledger loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitLedgerServiceRow) As List(Of String)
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
        ''' Transit ledger recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitLedgerServiceRow) As List(Of String)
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
        ''' Transit ledger reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitLedgerServiceRow) As List(Of String)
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
        ''' Transit ledger validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLedgerNo2(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger flags for sanction screening.
        ''' </summary>
        Public Function FindTransitLedgerByKey(ByVal deductibleAmount As Decimal) As List(Of TransitLedgerServiceRow)
            Dim result As New List(Of TransitLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit ledger loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As TransitLedgerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit ledger allocates so finance can reconcile.
        ''' </summary>
        Public Function FindTransitLedgerByKey2(ByVal ledgerNo As String) As List(Of TransitLedgerServiceRow)
            Dim result As New List(Of TransitLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_LEDGER WHERE LEDGER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ledgerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit ledger flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit ledger allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitLedgerByKey3(ByVal portOfDischarge As String) As List(Of TransitLedgerServiceRow)
            Dim result As New List(Of TransitLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit ledger screens for the nightly close.
        ''' </summary>
        Public Function FindTransitLedgerByStatus(ByVal effectiveDate As Date) As List(Of TransitLedgerServiceRow)
            Dim result As New List(Of TransitLedgerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLedgerServiceRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
