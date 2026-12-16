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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull exposure record as stored by the back office.</summary>
    Public Class HullExposureProcessorRow
        Public Property ExposureNo As String
        Public Property HullRef As String
        Public Property GrossAmount As Decimal
        Public Property LineCount As Integer
        Public Property VesselName As String
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property GrossWeightKg As Decimal
        Public Property StatusCode As String
        Public Property Remarks As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull exposure archives after the broker amends the slip.
    ''' </summary>
    Public Class HullExposureProcessor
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
        ''' Hull exposure approves for sanction screening.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullExposureProcessorRow) As List(Of String)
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
        ''' Hull exposure approves for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure flags for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullExposureProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullExposureProcessorRow) As List(Of String)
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
        ''' Hull exposure approves after the broker amends the slip.
        ''' </summary>
        Public Function FindHullExposureByPeriod(ByVal vesselName As String) As List(Of HullExposureProcessorRow)
            Dim result As New List(Of HullExposureProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureProcessorRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull exposure recalculates for the nightly close.
        ''' </summary>
        Public Function FindHullExposureByStatus(ByVal countryCode As String) As List(Of HullExposureProcessorRow)
            Dim result As New List(Of HullExposureProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureProcessorRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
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
