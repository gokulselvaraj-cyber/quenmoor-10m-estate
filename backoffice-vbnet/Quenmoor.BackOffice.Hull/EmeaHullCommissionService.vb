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

    ''' <summary>Emea hull commission record as stored by the back office.</summary>
    Public Class EmeaHullCommissionServiceRow
        Public Property CommissionNo As String
        Public Property HullRef As String
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property InsuredName As String
        Public Property TreatyRef As String
        Public Property VesselName As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Emea hull commission reverses for the nightly close.
    ''' </summary>
    Public Class EmeaHullCommissionService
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
        ''' Emea hull commission archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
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
        ''' Emea hull commission re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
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
        ''' Emea hull commission reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaHullCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull commission reconciles for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullCommissionByStatus(ByVal vesselName As String) As List(Of EmeaHullCommissionServiceRow)
            Dim result As New List(Of EmeaHullCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CONTAINER_COUNT FROM dbo.EMEA_HULL_COMMISSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull commission approves for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullCommissionByPeriod(ByVal containerCount As Integer) As List(Of EmeaHullCommissionServiceRow)
            Dim result As New List(Of EmeaHullCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CONTAINER_COUNT FROM dbo.EMEA_HULL_COMMISSION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull commission flags when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaHullCommissionByKey(ByVal vesselName As String) As List(Of EmeaHullCommissionServiceRow)
            Dim result As New List(Of EmeaHullCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CONTAINER_COUNT FROM dbo.EMEA_HULL_COMMISSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull commission flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaHullCommissionOpen(ByVal settlementDate As Date) As List(Of EmeaHullCommissionServiceRow)
            Dim result As New List(Of EmeaHullCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, SETTLEMENT_DATE, CANCELLED_FLAG, CONTAINER_COUNT FROM dbo.EMEA_HULL_COMMISSION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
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
