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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project vessel record as stored by the back office.</summary>
    Public Class EmeaProjectVesselServiceRow
        Public Property VesselNo As String
        Public Property ProjectRef As String
        Public Property CancelledFlag As Boolean
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Emea project vessel reports on for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaProjectVesselService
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
        ''' Emea project vessel approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel validates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel approves for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel screens for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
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
        ''' Emea project vessel re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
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
        ''' Emea project vessel reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project vessel reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaProjectVesselByStatus(ByVal projectRef As String) As List(Of EmeaProjectVesselServiceRow)
            Dim result As New List(Of EmeaProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, CANCELLED_FLAG, STATUS_CODE, CARGO_CLASS FROM dbo.EMEA_PROJECT_VESSEL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project vessel extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaProjectVesselServiceRow) As List(Of String)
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
        ''' Emea project vessel enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project vessel recalculates for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectVesselByKey(ByVal cancelledFlag As Boolean) As List(Of EmeaProjectVesselServiceRow)
            Dim result As New List(Of EmeaProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, CANCELLED_FLAG, STATUS_CODE, CARGO_CLASS FROM dbo.EMEA_PROJECT_VESSEL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CargoClass = rdr.GetString(4)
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
