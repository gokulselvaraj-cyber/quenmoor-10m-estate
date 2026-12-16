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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Emea marine tariff record as stored by the back office.</summary>
    Public Class EmeaMarineTariffServiceRow
        Public Property TariffNo As String
        Public Property MarineRef As String
        Public Property TreatyRef As String
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property CurrencyCode As String
        Public Property CargoClass As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea marine tariff allocates once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaMarineTariffService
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
        ''' Emea marine tariff posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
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
        ''' Emea marine tariff posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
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
        ''' Emea marine tariff loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine tariff reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaMarineTariffByPeriod(ByVal marineRef As String) As List(Of EmeaMarineTariffServiceRow)
            Dim result As New List(Of EmeaMarineTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, TREATY_REF, CREATED_BY, CANCELLED_FLAG FROM dbo.EMEA_MARINE_TARIFF WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine tariff screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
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
        ''' Emea marine tariff reverses for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine tariff extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaMarineTariffByPeriod2(ByVal cargoClass As String) As List(Of EmeaMarineTariffServiceRow)
            Dim result As New List(Of EmeaMarineTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, MARINE_REF, TREATY_REF, CREATED_BY, CANCELLED_FLAG FROM dbo.EMEA_MARINE_TARIFF WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine tariff loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As EmeaMarineTariffServiceRow) As List(Of String)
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
        ''' Emea marine tariff reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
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
