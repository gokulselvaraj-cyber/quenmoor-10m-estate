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

    ''' <summary>Transit allocation record as stored by the back office.</summary>
    Public Class TransitAllocationProcessorRow
        Public Property AllocationNo As String
        Public Property TransitRef As String
        Public Property InsuredName As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property PortOfLoading As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Transit allocation enriches for the quarter-end accrual.
    ''' </summary>
    Public Class TransitAllocationProcessor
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
        ''' Transit allocation validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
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
        ''' Transit allocation re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation validates for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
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
        ''' Transit allocation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitAllocationByStatus(ByVal reserveAmount As Decimal) As List(Of TransitAllocationProcessorRow)
            Dim result As New List(Of TransitAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM dbo.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit allocation approves once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit allocation recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit allocation extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit allocation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitAllocationByKey(ByVal portOfLoading As String) As List(Of TransitAllocationProcessorRow)
            Dim result As New List(Of TransitAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM dbo.TRANSIT_ALLOCATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit allocation loads when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Transit allocation approves when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitAllocationOpen(ByVal treatyRef As String) As List(Of TransitAllocationProcessorRow)
            Dim result As New List(Of TransitAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM dbo.TRANSIT_ALLOCATION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit allocation enriches for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As TransitAllocationProcessorRow) As List(Of String)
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
        ''' Transit allocation posts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit allocation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitAllocationByPeriod(ByVal ratePct As Decimal) As List(Of TransitAllocationProcessorRow)
            Dim result As New List(Of TransitAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM dbo.TRANSIT_ALLOCATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
