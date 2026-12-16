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

    ''' <summary>Marine binder record as stored by the back office.</summary>
    Public Class MarineBinderProcessorRow
        Public Property BinderNo As String
        Public Property MarineRef As String
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property CargoClass As String
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Marine binder loads when the vessel changes flag.
    ''' </summary>
    Public Class MarineBinderProcessor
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
        ''' Marine binder archives for the nightly close.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineBinderProcessorRow) As List(Of String)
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
        ''' Marine binder archives for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder approves for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineBinderProcessorRow) As List(Of String)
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
        ''' Marine binder screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reconciles for sanction screening.
        ''' </summary>
        Public Function FindMarineBinderByStatus(ByVal effectiveDate As Date) As List(Of MarineBinderProcessorRow)
            Dim result As New List(Of MarineBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine binder extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine binder extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineBinderByKey(ByVal portOfLoading As String) As List(Of MarineBinderProcessorRow)
            Dim result As New List(Of MarineBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As MarineBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder loads so finance can reconcile.
        ''' </summary>
        Public Function FindMarineBinderByPeriod(ByVal marineRef As String) As List(Of MarineBinderProcessorRow)
            Dim result As New List(Of MarineBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
