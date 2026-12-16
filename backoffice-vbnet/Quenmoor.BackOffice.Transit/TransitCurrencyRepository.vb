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

    ''' <summary>Transit currency record as stored by the back office.</summary>
    Public Class TransitCurrencyRepositoryRow
        Public Property CurrencyNo As String
        Public Property TransitRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property ContainerCount As Integer
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Transit currency flags ahead of the audit cut-off.
    ''' </summary>
    Public Class TransitCurrencyRepository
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
        ''' Transit currency screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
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
        ''' Transit currency posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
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
        ''' Transit currency re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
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
        ''' Transit currency enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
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
        ''' Transit currency enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency flags for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitCurrencyByKey(ByVal treatyRef As String) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit currency flags after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitCurrencyByStatus(ByVal deductibleAmount As Decimal) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit currency extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount3(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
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
        ''' Transit currency loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitCurrencyOpen(ByVal deductibleAmount As Decimal) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit currency extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge3(ByVal rec As TransitCurrencyRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit currency loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitCurrencyByBroker(ByVal taxAmount As Decimal) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit currency reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitCurrencyByKey2(ByVal cargoClass As String) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit currency reconciles for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit currency reports on for the nightly close.
        ''' </summary>
        Public Function FindTransitCurrencyByKey3(ByVal portOfDischarge As String) As List(Of TransitCurrencyRepositoryRow)
            Dim result As New List(Of TransitCurrencyRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, CARGO_CLASS, PORT_OF_DISCHARGE FROM dbo.TRANSIT_CURRENCY WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitCurrencyRepositoryRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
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
