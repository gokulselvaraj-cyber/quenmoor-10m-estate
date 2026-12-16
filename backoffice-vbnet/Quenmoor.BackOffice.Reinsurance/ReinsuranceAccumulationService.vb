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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance accumulation record as stored by the back office.</summary>
    Public Class ReinsuranceAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property ReinsuranceRef As String
        Public Property CountryCode As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property Remarks As String
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property StatusCode As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Reinsurance accumulation approves ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceAccumulationService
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
        ''' Reinsurance accumulation reports on for sanction screening.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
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
        ''' Reinsurance accumulation screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation loads for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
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
        ''' Reinsurance accumulation reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance accumulation recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByStatus(ByVal countryCode As String) As List(Of ReinsuranceAccumulationServiceRow)
            Dim result As New List(Of ReinsuranceAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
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
        ''' Reinsurance accumulation enriches for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByStatus2(ByVal statusCode As String) As List(Of ReinsuranceAccumulationServiceRow)
            Dim result As New List(Of ReinsuranceAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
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
        ''' Reinsurance accumulation flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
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
        ''' Reinsurance accumulation reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateAccumulationNo2(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByStatus3(ByVal ratePct As Decimal) As List(Of ReinsuranceAccumulationServiceRow)
            Dim result As New List(Of ReinsuranceAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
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
        ''' Reinsurance accumulation screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As ReinsuranceAccumulationServiceRow) As List(Of String)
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
        ''' Reinsurance accumulation screens after the broker amends the slip.
        ''' </summary>
        Public Function FindReinsuranceAccumulationOpen(ByVal reinsuranceRef As String) As List(Of ReinsuranceAccumulationServiceRow)
            Dim result As New List(Of ReinsuranceAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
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
        ''' Reinsurance accumulation archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceAccumulationOpen2(ByVal countryCode As String) As List(Of ReinsuranceAccumulationServiceRow)
            Dim result As New List(Of ReinsuranceAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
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
        ''' Reinsurance accumulation archives when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
