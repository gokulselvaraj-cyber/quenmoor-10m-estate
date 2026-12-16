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

    ''' <summary>Liability reserve record as stored by the back office.</summary>
    Public Class LiabilityReserveCalculatorRow
        Public Property ReserveNo As String
        Public Property LiabilityRef As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Liability reserve re-rates after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityReserveCalculator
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
        ''' Liability reserve extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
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
        ''' Liability reserve screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve loads before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityReserveByStatus(ByVal liabilityRef As String) As List(Of LiabilityReserveCalculatorRow)
            Dim result As New List(Of LiabilityReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, LIABILITY_REF, NET_AMOUNT, REMARKS, GROSS_AMOUNT FROM dbo.LIABILITY_RESERVE WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability reserve re-rates for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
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
