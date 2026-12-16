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

    ''' <summary>Cargo manifest record as stored by the back office.</summary>
    Public Class CargoManifestRepositoryRow
        Public Property ManifestNo As String
        Public Property CargoRef As String
        Public Property ContainerCount As Integer
        Public Property CountryCode As String
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property CreatedBy As String
        Public Property EffectiveDate As Date
        Public Property CurrencyCode As String
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property TreatyRef As String
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Cargo manifest allocates when the surveyor report arrives.
    ''' </summary>
    Public Class CargoManifestRepository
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
        ''' Cargo manifest approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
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
        ''' Cargo manifest validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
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
        ''' Cargo manifest extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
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
        ''' Cargo manifest posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest archives for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest posts for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest reports on for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoManifestByKey(ByVal lineCount As Integer) As List(Of CargoManifestRepositoryRow)
            Dim result As New List(Of CargoManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, CARGO_REF, CONTAINER_COUNT, COUNTRY_CODE, QUANTITY FROM dbo.CARGO_MANIFEST WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo manifest approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo manifest allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo manifest reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoManifestOpen(ByVal createdBy As String) As List(Of CargoManifestRepositoryRow)
            Dim result As New List(Of CargoManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, CARGO_REF, CONTAINER_COUNT, COUNTRY_CODE, QUANTITY FROM dbo.CARGO_MANIFEST WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo manifest validates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo manifest posts for the claims handler queue.
        ''' </summary>
        Public Function FindCargoManifestOpen2(ByVal treatyRef As String) As List(Of CargoManifestRepositoryRow)
            Dim result As New List(Of CargoManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, CARGO_REF, CONTAINER_COUNT, COUNTRY_CODE, QUANTITY FROM dbo.CARGO_MANIFEST WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo manifest approves when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Cargo manifest loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoManifestByPeriod(ByVal createdBy As String) As List(Of CargoManifestRepositoryRow)
            Dim result As New List(Of CargoManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, CARGO_REF, CONTAINER_COUNT, COUNTRY_CODE, QUANTITY FROM dbo.CARGO_MANIFEST WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo manifest extracts for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As CargoManifestRepositoryRow) As List(Of String)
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
        ''' Cargo manifest allocates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoManifestOpen3(ByVal currencyCode As String) As List(Of CargoManifestRepositoryRow)
            Dim result As New List(Of CargoManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, CARGO_REF, CONTAINER_COUNT, COUNTRY_CODE, QUANTITY FROM dbo.CARGO_MANIFEST WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
