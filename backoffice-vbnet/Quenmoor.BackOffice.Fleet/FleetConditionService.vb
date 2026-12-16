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

    ''' <summary>Fleet condition record as stored by the back office.</summary>
    Public Class FleetConditionServiceRow
        Public Property ConditionNo As String
        Public Property FleetRef As String
        Public Property EffectiveDate As Date
        Public Property Quantity As Integer
        Public Property ReserveAmount As Decimal
        Public Property VoyageRef As String
        Public Property VesselName As String
        Public Property Remarks As String
        Public Property GrossWeightKg As Decimal
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Fleet condition extracts for the nightly close.
    ''' </summary>
    Public Class FleetConditionService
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
        ''' Fleet condition posts for the nightly close.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition extracts for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetConditionServiceRow) As List(Of String)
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
        ''' Fleet condition validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition posts for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition flags for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetConditionServiceRow) As List(Of String)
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
        ''' Fleet condition archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition enriches when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet condition extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetConditionByBroker(ByVal grossWeightKg As Decimal) As List(Of FleetConditionServiceRow)
            Dim result As New List(Of FleetConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM dbo.FLEET_CONDITION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet condition re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetConditionByBroker2(ByVal reserveAmount As Decimal) As List(Of FleetConditionServiceRow)
            Dim result As New List(Of FleetConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM dbo.FLEET_CONDITION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet condition recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As FleetConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet condition posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetConditionByStatus(ByVal conditionNo As String) As List(Of FleetConditionServiceRow)
            Dim result As New List(Of FleetConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM dbo.FLEET_CONDITION WHERE CONDITION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", conditionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet condition validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetConditionByBroker3(ByVal quantity As Integer) As List(Of FleetConditionServiceRow)
            Dim result As New List(Of FleetConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM dbo.FLEET_CONDITION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
