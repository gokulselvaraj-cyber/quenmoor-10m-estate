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
    Public Class LiabilityReserveImporterRow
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
    ''' Liability reserve screens so finance can reconcile.
    ''' </summary>
    Public Class LiabilityReserveImporter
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
        ''' Liability reserve loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve posts for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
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
        ''' Liability reserve flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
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
        ''' Liability reserve screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability reserve enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability reserve allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityReserveByKey(ByVal settlementDate As Date) As List(Of LiabilityReserveImporterRow)
            Dim result As New List(Of LiabilityReserveImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, LIABILITY_REF, NET_AMOUNT, REMARKS, GROSS_AMOUNT FROM dbo.LIABILITY_RESERVE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReserveImporterRow()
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
        ''' Liability reserve re-rates for the nightly close.
        ''' </summary>
        Public Function FindLiabilityReserveByBroker(ByVal netAmount As Decimal) As List(Of LiabilityReserveImporterRow)
            Dim result As New List(Of LiabilityReserveImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, LIABILITY_REF, NET_AMOUNT, REMARKS, GROSS_AMOUNT FROM dbo.LIABILITY_RESERVE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityReserveImporterRow()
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
        ''' Liability reserve enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount3(ByVal rec As LiabilityReserveImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
