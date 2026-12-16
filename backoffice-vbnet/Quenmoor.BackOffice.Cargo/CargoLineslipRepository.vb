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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo lineslip record as stored by the back office.</summary>
    Public Class CargoLineslipRepositoryRow
        Public Property LineslipNo As String
        Public Property CargoRef As String
        Public Property NetAmount As Decimal
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property CreatedBy As String
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property Remarks As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Cargo lineslip reconciles before it reaches the ledger.
    ''' </summary>
    Public Class CargoLineslipRepository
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
        ''' Cargo lineslip reports on for sanction screening.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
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
        ''' Cargo lineslip validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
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
        ''' Cargo lineslip validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip reports on for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip allocates ahead of the audit cut-off.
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
        ''' Cargo lineslip archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate3(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoLineslipByStatus(ByVal remarks As String) As List(Of CargoLineslipRepositoryRow)
            Dim result As New List(Of CargoLineslipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM dbo.CARGO_LINESLIP WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLineslipRepositoryRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo lineslip validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo lineslip re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineslipNo2(ByVal rec As CargoLineslipRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo lineslip extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoLineslipByStatus2(ByVal createdBy As String) As List(Of CargoLineslipRepositoryRow)
            Dim result As New List(Of CargoLineslipRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM dbo.CARGO_LINESLIP WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoLineslipRepositoryRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.Quantity = rdr.GetInt32(3)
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
