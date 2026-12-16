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

    ''' <summary>Cargo settlement record as stored by the back office.</summary>
    Public Class CargoSettlementRepositoryRow
        Public Property SettlementNo As String
        Public Property CargoRef As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property TreatyRef As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo settlement reports on when the surveyor report arrives.
    ''' </summary>
    Public Class CargoSettlementRepository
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
        ''' Cargo settlement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement validates for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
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
        ''' Cargo settlement extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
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
        ''' Cargo settlement extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement approves for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As CargoSettlementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo settlement allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoSettlementByPeriod(ByVal sumInsured As Decimal) As List(Of CargoSettlementRepositoryRow)
            Dim result As New List(Of CargoSettlementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, CARGO_REF, SUM_INSURED, VOYAGE_REF, TAX_AMOUNT FROM dbo.CARGO_SETTLEMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoSettlementRepositoryRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo settlement flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoSettlementByKey(ByVal settlementDate As Date) As List(Of CargoSettlementRepositoryRow)
            Dim result As New List(Of CargoSettlementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, CARGO_REF, SUM_INSURED, VOYAGE_REF, TAX_AMOUNT FROM dbo.CARGO_SETTLEMENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoSettlementRepositoryRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo settlement flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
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
