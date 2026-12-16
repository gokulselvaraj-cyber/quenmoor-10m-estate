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

    ''' <summary>Fleet insured record as stored by the back office.</summary>
    Public Class FleetInsuredProcessorRow
        Public Property InsuredNo As String
        Public Property FleetRef As String
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property CargoClass As String
        Public Property ExpiryDate As Date
        Public Property TreatyRef As String
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Fleet insured enriches for the nightly close.
    ''' </summary>
    Public Class FleetInsuredProcessor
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
        ''' Fleet insured allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured extracts for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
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
        ''' Fleet insured extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured screens so finance can reconcile.
        ''' </summary>
        Public Function FindFleetInsuredOpen(ByVal cancelledFlag As Boolean) As List(Of FleetInsuredProcessorRow)
            Dim result As New List(Of FleetInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM dbo.FLEET_INSURED WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet insured archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetInsuredByStatus(ByVal settlementDate As Date) As List(Of FleetInsuredProcessorRow)
            Dim result As New List(Of FleetInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM dbo.FLEET_INSURED WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet insured reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet insured archives for the claims handler queue.
        ''' </summary>
        Public Function FindFleetInsuredByStatus2(ByVal treatyRef As String) As List(Of FleetInsuredProcessorRow)
            Dim result As New List(Of FleetInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM dbo.FLEET_INSURED WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet insured extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetInsuredByBroker(ByVal containerCount As Integer) As List(Of FleetInsuredProcessorRow)
            Dim result As New List(Of FleetInsuredProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM dbo.FLEET_INSURED WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetInsuredProcessorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.CargoClass = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet insured reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet insured flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As FleetInsuredProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet insured allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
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
