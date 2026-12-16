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

    ''' <summary>Cargo cession record as stored by the back office.</summary>
    Public Class CargoCessionCalculatorRow
        Public Property CessionNo As String
        Public Property CargoRef As String
        Public Property Priority As Integer
        Public Property CountryCode As String
        Public Property TreatyRef As String
        Public Property Quantity As Integer
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal
        Public Property Remarks As String
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo cession reverses for the nightly close.
    ''' </summary>
    Public Class CargoCessionCalculator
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
        ''' Cargo cession screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession validates for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession reverses for the nightly close.
        ''' </summary>
        Public Function FindCargoCessionByKey(ByVal countryCode As String) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession archives for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo cession posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindCargoCessionByBroker(ByVal cargoRef As String) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession posts for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo cession enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As CargoCessionCalculatorRow) As List(Of String)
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
        ''' Cargo cession posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoCessionByKey2(ByVal netAmount As Decimal) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession posts for the claims handler queue.
        ''' </summary>
        Public Function FindCargoCessionByPeriod(ByVal ratePct As Decimal) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoCessionByStatus(ByVal priority As Integer) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession archives for the nightly close.
        ''' </summary>
        Public Function FindCargoCessionByBroker2(ByVal priority As Integer) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession screens for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoCessionByStatus2(ByVal remarks As String) As List(Of CargoCessionCalculatorRow)
            Dim result As New List(Of CargoCessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM dbo.CARGO_CESSION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCessionCalculatorRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo cession reconciles after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
