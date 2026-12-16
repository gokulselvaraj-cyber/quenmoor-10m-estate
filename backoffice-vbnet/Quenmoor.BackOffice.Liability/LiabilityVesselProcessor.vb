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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability vessel record as stored by the back office.</summary>
    Public Class LiabilityVesselProcessorRow
        Public Property VesselNo As String
        Public Property LiabilityRef As String
        Public Property VesselName As String
        Public Property StatusCode As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property TaxAmount As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Liability vessel recalculates for the monthly bordereau.
    ''' </summary>
    Public Class LiabilityVesselProcessor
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
        ''' Liability vessel re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel loads for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel flags for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability vessel flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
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
        ''' Liability vessel posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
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
        ''' Liability vessel posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability vessel screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As LiabilityVesselProcessorRow) As List(Of String)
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
        ''' Liability vessel approves for the monthly bordereau.
        ''' </summary>
        Public Function FindLiabilityVesselByStatus(ByVal statusCode As String) As List(Of LiabilityVesselProcessorRow)
            Dim result As New List(Of LiabilityVesselProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM dbo.LIABILITY_VESSEL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityVesselProcessorRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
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
