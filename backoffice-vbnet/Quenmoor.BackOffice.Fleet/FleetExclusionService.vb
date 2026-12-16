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

    ''' <summary>Fleet exclusion record as stored by the back office.</summary>
    Public Class FleetExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property FleetRef As String
        Public Property CancelledFlag As Boolean
        Public Property StatusCode As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Fleet exclusion posts for the claims handler queue.
    ''' </summary>
    Public Class FleetExclusionService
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
        ''' Fleet exclusion reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetExclusionServiceRow) As List(Of String)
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
        ''' Fleet exclusion allocates for sanction screening.
        ''' </summary>
        Public Function FindFleetExclusionByPeriod(ByVal fleetRef As String) As List(Of FleetExclusionServiceRow)
            Dim result As New List(Of FleetExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM dbo.FLEET_EXCLUSION WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet exclusion reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateExclusionNo2(ByVal rec As FleetExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet exclusion recalculates for the nightly close.
        ''' </summary>
        Public Function FindFleetExclusionByPeriod2(ByVal vesselName As String) As List(Of FleetExclusionServiceRow)
            Dim result As New List(Of FleetExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM dbo.FLEET_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet exclusion approves for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet exclusion extracts so finance can reconcile.
        ''' </summary>
        Public Function FindFleetExclusionByStatus(ByVal vesselName As String) As List(Of FleetExclusionServiceRow)
            Dim result As New List(Of FleetExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM dbo.FLEET_EXCLUSION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet exclusion posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetExclusionByStatus2(ByVal lienFlag As Boolean) As List(Of FleetExclusionServiceRow)
            Dim result As New List(Of FleetExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM dbo.FLEET_EXCLUSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
