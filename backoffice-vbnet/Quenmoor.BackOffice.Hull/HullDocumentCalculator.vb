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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull document record as stored by the back office.</summary>
    Public Class HullDocumentCalculatorRow
        Public Property DocumentNo As String
        Public Property HullRef As String
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property Priority As Integer
        Public Property SettlementDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Hull document enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class HullDocumentCalculator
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
        ''' Hull document posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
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
        ''' Hull document approves for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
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
        ''' Hull document allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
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
        ''' Hull document reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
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
        ''' Hull document flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull document flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDocumentNo2(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull document validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull document re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullDocumentByPeriod(ByVal expiryDate As Date) As List(Of HullDocumentCalculatorRow)
            Dim result As New List(Of HullDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM dbo.HULL_DOCUMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull document validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullDocumentByPeriod2(ByVal brokerRef As String) As List(Of HullDocumentCalculatorRow)
            Dim result As New List(Of HullDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM dbo.HULL_DOCUMENT WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull document extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindHullDocumentByBroker(ByVal ratePct As Decimal) As List(Of HullDocumentCalculatorRow)
            Dim result As New List(Of HullDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM dbo.HULL_DOCUMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull document enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull document allocates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull document allocates for the claims handler queue.
        ''' </summary>
        Public Function FindHullDocumentByStatus(ByVal settlementDate As Date) As List(Of HullDocumentCalculatorRow)
            Dim result As New List(Of HullDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM dbo.HULL_DOCUMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull document reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As HullDocumentCalculatorRow) As List(Of String)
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
        ''' Hull document extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindHullDocumentByKey(ByVal lienFlag As Boolean) As List(Of HullDocumentCalculatorRow)
            Dim result As New List(Of HullDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM dbo.HULL_DOCUMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Priority = rdr.GetInt32(4)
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
