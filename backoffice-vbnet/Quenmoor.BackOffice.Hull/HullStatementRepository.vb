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

    ''' <summary>Hull statement record as stored by the back office.</summary>
    Public Class HullStatementRepositoryRow
        Public Property StatementNo As String
        Public Property HullRef As String
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Hull statement reconciles so finance can reconcile.
    ''' </summary>
    Public Class HullStatementRepository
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
        ''' Hull statement reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullStatementRepositoryRow) As List(Of String)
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
        ''' Hull statement allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullStatementOpen(ByVal taxAmount As Decimal) As List(Of HullStatementRepositoryRow)
            Dim result As New List(Of HullStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.HULL_STATEMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull statement posts so finance can reconcile.
        ''' </summary>
        Public Function FindHullStatementByKey(ByVal cargoClass As String) As List(Of HullStatementRepositoryRow)
            Dim result As New List(Of HullStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.HULL_STATEMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull statement approves after the broker amends the slip.
        ''' </summary>
        Public Function FindHullStatementOpen2(ByVal taxAmount As Decimal) As List(Of HullStatementRepositoryRow)
            Dim result As New List(Of HullStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.HULL_STATEMENT WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull statement loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullStatementByKey2(ByVal createdTs As DateTime) As List(Of HullStatementRepositoryRow)
            Dim result As New List(Of HullStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.HULL_STATEMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull statement approves for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement extracts so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull statement recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As HullStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull statement archives before it reaches the ledger.
        ''' </summary>
        Public Function FindHullStatementByBroker(ByVal reserveAmount As Decimal) As List(Of HullStatementRepositoryRow)
            Dim result As New List(Of HullStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, HULL_REF, RATE_PCT, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.HULL_STATEMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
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
