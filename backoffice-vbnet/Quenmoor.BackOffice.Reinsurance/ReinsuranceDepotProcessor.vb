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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance depot record as stored by the back office.</summary>
    Public Class ReinsuranceDepotProcessorRow
        Public Property DepotNo As String
        Public Property ReinsuranceRef As String
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property NetAmount As Decimal
        Public Property VesselName As String
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property CancelledFlag As Boolean
        Public Property Quantity As Integer
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Reinsurance depot enriches after the broker amends the slip.
    ''' </summary>
    Public Class ReinsuranceDepotProcessor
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
        ''' Reinsurance depot posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot flags for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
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
        ''' Reinsurance depot loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot approves for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot approves for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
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
        ''' Reinsurance depot recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceDepotProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance depot allocates for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance depot validates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceDepotByKey(ByVal cancelledFlag As Boolean) As List(Of ReinsuranceDepotProcessorRow)
            Dim result As New List(Of ReinsuranceDepotProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.REINSURANCE_DEPOT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDepotProcessorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance depot re-rates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceDepotOpen(ByVal netAmount As Decimal) As List(Of ReinsuranceDepotProcessorRow)
            Dim result As New List(Of ReinsuranceDepotProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.REINSURANCE_DEPOT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDepotProcessorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance depot validates for the nightly close.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance depot approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceDepotByPeriod(ByVal remarks As String) As List(Of ReinsuranceDepotProcessorRow)
            Dim result As New List(Of ReinsuranceDepotProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, REINSURANCE_REF, LIEN_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM dbo.REINSURANCE_DEPOT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceDepotProcessorRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SurveyorRef = rdr.GetString(4)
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
