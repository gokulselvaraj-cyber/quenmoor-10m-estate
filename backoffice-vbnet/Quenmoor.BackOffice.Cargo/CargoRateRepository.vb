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

    ''' <summary>Cargo rate record as stored by the back office.</summary>
    Public Class CargoRateRepositoryRow
        Public Property RateNo As String
        Public Property CargoRef As String
        Public Property CreatedTs As DateTime
        Public Property SumInsured As Decimal
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property TaxAmount As Decimal
        Public Property InsuredName As String
        Public Property CountryCode As String
        Public Property GrossAmount As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo rate posts once the treaty year rolls over.
    ''' </summary>
    Public Class CargoRateRepository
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
        ''' Cargo rate enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoRateRepositoryRow) As List(Of String)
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
        ''' Cargo rate reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoRateRepositoryRow) As List(Of String)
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
        ''' Cargo rate validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoRateRepositoryRow) As List(Of String)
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
        ''' Cargo rate reconciles for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo rate re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo rate reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoRateByBroker(ByVal insuredName As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindCargoRateByStatus(ByVal insuredName As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate flags for the claims handler queue.
        ''' </summary>
        Public Function FindCargoRateByPeriod(ByVal cargoClass As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoRateByStatus2(ByVal cargoClass As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoRateByPeriod2(ByVal countryCode As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate recalculates for the nightly close.
        ''' </summary>
        Public Function FindCargoRateByStatus3(ByVal insuredName As String) As List(Of CargoRateRepositoryRow)
            Dim result As New List(Of CargoRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, CREATED_TS, SUM_INSURED, CARGO_CLASS FROM dbo.CARGO_RATE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo rate loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo rate reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As CargoRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
