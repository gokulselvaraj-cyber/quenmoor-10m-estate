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
    Public Class HullExposureImporterRow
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
    ''' Hull exposure recalculates when the vessel changes flag.
    ''' </summary>
    Public Class HullExposureImporter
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
        ''' Hull exposure allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullExposureImporterRow) As List(Of String)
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
        ''' Hull exposure reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullExposureImporterRow) As List(Of String)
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
        ''' Hull exposure validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullExposureImporterRow) As List(Of String)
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
        ''' Hull exposure archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullExposureImporterRow) As List(Of String)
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
        ''' Hull exposure extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull exposure validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullExposureByBroker(ByVal exposureNo As String) As List(Of HullExposureImporterRow)
            Dim result As New List(Of HullExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE EXPOSURE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exposureNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureImporterRow()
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
        ''' Hull exposure flags for the claims handler queue.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull exposure posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull exposure re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullExposureByStatus(ByVal remarks As String) As List(Of HullExposureImporterRow)
            Dim result As New List(Of HullExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureImporterRow()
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
        ''' Hull exposure allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullExposureOpen(ByVal vesselName As String) As List(Of HullExposureImporterRow)
            Dim result As New List(Of HullExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureImporterRow()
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
        ''' Hull exposure reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull exposure screens for sanction screening.
        ''' </summary>
        Public Function FindHullExposureByKey(ByVal grossAmount As Decimal) As List(Of HullExposureImporterRow)
            Dim result As New List(Of HullExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureImporterRow()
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
        ''' Hull exposure recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullExposureByBroker2(ByVal grossAmount As Decimal) As List(Of HullExposureImporterRow)
            Dim result As New List(Of HullExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, HULL_REF, GROSS_AMOUNT, LINE_COUNT, VESSEL_NAME FROM dbo.HULL_EXPOSURE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullExposureImporterRow()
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
        ''' Hull exposure screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As HullExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull exposure allocates for sanction screening.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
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
