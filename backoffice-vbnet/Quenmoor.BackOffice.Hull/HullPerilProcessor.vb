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

    ''' <summary>Hull peril record as stored by the back office.</summary>
    Public Class HullPerilProcessorRow
        Public Property PerilNo As String
        Public Property HullRef As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property VesselName As String
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Hull peril extracts for the nightly close.
    ''' </summary>
    Public Class HullPerilProcessor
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
        ''' Hull peril posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullPerilProcessorRow) As List(Of String)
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
        ''' Hull peril screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullPerilProcessorRow) As List(Of String)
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
        ''' Hull peril reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril archives for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull peril reports on for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullPerilProcessorRow) As List(Of String)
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
        ''' Hull peril reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullPerilByBroker(ByVal perilCode As String) As List(Of HullPerilProcessorRow)
            Dim result As New List(Of HullPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM dbo.HULL_PERIL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull peril flags ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
