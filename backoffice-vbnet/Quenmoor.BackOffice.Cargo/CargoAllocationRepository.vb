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

    ''' <summary>Cargo allocation record as stored by the back office.</summary>
    Public Class CargoAllocationRepositoryRow
        Public Property AllocationNo As String
        Public Property CargoRef As String
        Public Property VesselName As String
        Public Property TaxAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property CurrencyCode As String
        Public Property ContactEmail As String
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Cargo allocation re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class CargoAllocationRepository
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
        ''' Cargo allocation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation allocates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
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
        ''' Cargo allocation loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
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
        ''' Cargo allocation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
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
        ''' Cargo allocation loads for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation flags for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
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
        ''' Cargo allocation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoAllocationOpen(ByVal grossAmount As Decimal) As List(Of CargoAllocationRepositoryRow)
            Dim result As New List(Of CargoAllocationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, CARGO_REF, VESSEL_NAME, TAX_AMOUNT, LIEN_FLAG FROM dbo.CARGO_ALLOCATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAllocationRepositoryRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo allocation archives when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoAllocationByKey(ByVal taxAmount As Decimal) As List(Of CargoAllocationRepositoryRow)
            Dim result As New List(Of CargoAllocationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, CARGO_REF, VESSEL_NAME, TAX_AMOUNT, LIEN_FLAG FROM dbo.CARGO_ALLOCATION WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAllocationRepositoryRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo allocation screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation flags after the broker amends the slip.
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

        ''' <summary>
        ''' Cargo allocation reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo allocation screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo allocation screens for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As CargoAllocationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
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
