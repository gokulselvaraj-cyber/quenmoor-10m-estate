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

    ''' <summary>Hull vessel record as stored by the back office.</summary>
    Public Class HullVesselRepositoryRow
        Public Property VesselNo As String
        Public Property HullRef As String
        Public Property RatePct As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property BrokerRef As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Hull vessel reconciles for the claims handler queue.
    ''' </summary>
    Public Class HullVesselRepository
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
        ''' Hull vessel approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullVesselRepositoryRow) As List(Of String)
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
        ''' Hull vessel posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullVesselRepositoryRow) As List(Of String)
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
        ''' Hull vessel validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullVesselRepositoryRow) As List(Of String)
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
        ''' Hull vessel archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As HullVesselRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull vessel enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullVesselByStatus(ByVal hullRef As String) As List(Of HullVesselRepositoryRow)
            Dim result As New List(Of HullVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, HULL_REF, RATE_PCT, GROSS_WEIGHT_KG, CREATED_BY FROM dbo.HULL_VESSEL WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull vessel reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindHullVesselByStatus2(ByVal lienFlag As Boolean) As List(Of HullVesselRepositoryRow)
            Dim result As New List(Of HullVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, HULL_REF, RATE_PCT, GROSS_WEIGHT_KG, CREATED_BY FROM dbo.HULL_VESSEL WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull vessel allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullVesselByPeriod(ByVal containerCount As Integer) As List(Of HullVesselRepositoryRow)
            Dim result As New List(Of HullVesselRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, HULL_REF, RATE_PCT, GROSS_WEIGHT_KG, CREATED_BY FROM dbo.HULL_VESSEL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullVesselRepositoryRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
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
