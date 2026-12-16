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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet claim record as stored by the back office.</summary>
    Public Class FleetClaimProcessorRow
        Public Property ClaimNo As String
        Public Property FleetRef As String
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property ContainerCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property Remarks As String
        Public Property GrossWeightKg As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Fleet claim recalculates when the surveyor report arrives.
    ''' </summary>
    Public Class FleetClaimProcessor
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
        ''' Fleet claim enriches for sanction screening.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetClaimProcessorRow) As List(Of String)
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
        ''' Fleet claim extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim flags for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetClaimProcessorRow) As List(Of String)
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
        ''' Fleet claim recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As FleetClaimProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet claim loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetClaimOpen(ByVal settlementDate As Date) As List(Of FleetClaimProcessorRow)
            Dim result As New List(Of FleetClaimProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CONTAINER_COUNT FROM dbo.FLEET_CLAIM WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClaimProcessorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet claim enriches for the nightly close.
        ''' </summary>
        Public Function FindFleetClaimByStatus(ByVal fleetRef As String) As List(Of FleetClaimProcessorRow)
            Dim result As New List(Of FleetClaimProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CONTAINER_COUNT FROM dbo.FLEET_CLAIM WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClaimProcessorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet claim re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindFleetClaimByStatus2(ByVal voyageRef As String) As List(Of FleetClaimProcessorRow)
            Dim result As New List(Of FleetClaimProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CONTAINER_COUNT FROM dbo.FLEET_CLAIM WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetClaimProcessorRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
