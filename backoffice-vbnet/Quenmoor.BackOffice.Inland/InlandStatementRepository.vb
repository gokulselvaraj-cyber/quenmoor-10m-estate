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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland statement record as stored by the back office.</summary>
    Public Class InlandStatementRepositoryRow
        Public Property StatementNo As String
        Public Property InlandRef As String
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property SettlementDate As Date
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Inland statement loads for the monthly bordereau.
    ''' </summary>
    Public Class InlandStatementRepository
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
        ''' Inland statement extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement loads for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement validates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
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
        ''' Inland statement screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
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
        ''' Inland statement approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandStatementByKey(ByVal deductibleAmount As Decimal) As List(Of InlandStatementRepositoryRow)
            Dim result As New List(Of InlandStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.INLAND_STATEMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland statement posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland statement reverses for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As InlandStatementRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland statement posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland statement approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandStatementOpen(ByVal cargoClass As String) As List(Of InlandStatementRepositoryRow)
            Dim result As New List(Of InlandStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.INLAND_STATEMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland statement archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland statement re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandStatementByBroker(ByVal countryCode As String) As List(Of InlandStatementRepositoryRow)
            Dim result As New List(Of InlandStatementRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM dbo.INLAND_STATEMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandStatementRepositoryRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland statement reports on when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
