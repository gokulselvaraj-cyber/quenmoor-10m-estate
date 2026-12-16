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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore peril record as stored by the back office.</summary>
    Public Class OffshorePerilServiceRow
        Public Property PerilNo As String
        Public Property OffshoreRef As String
        Public Property SurveyorRef As String
        Public Property ContainerCount As Integer
        Public Property PortOfLoading As String
        Public Property GrossWeightKg As Decimal
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore peril recalculates for the quarter-end accrual.
    ''' </summary>
    Public Class OffshorePerilService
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
        ''' Offshore peril re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshorePerilServiceRow) As List(Of String)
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
        ''' Offshore peril flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As OffshorePerilServiceRow) As List(Of String)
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
        ''' Offshore peril loads for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril flags for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshorePerilServiceRow) As List(Of String)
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
        ''' Offshore peril reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshorePerilByBroker(ByVal reserveAmount As Decimal) As List(Of OffshorePerilServiceRow)
            Dim result As New List(Of OffshorePerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_PERIL WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore peril extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilNo2(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril reports on for the nightly close.
        ''' </summary>
        Public Function FindOffshorePerilByPeriod(ByVal containerCount As Integer) As List(Of OffshorePerilServiceRow)
            Dim result As New List(Of OffshorePerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_PERIL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore peril extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshorePerilByStatus(ByVal updatedTs As DateTime) As List(Of OffshorePerilServiceRow)
            Dim result As New List(Of OffshorePerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_PERIL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore peril approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As OffshorePerilServiceRow) As List(Of String)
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
        ''' Offshore peril allocates so finance can reconcile.
        ''' </summary>
        Public Function FindOffshorePerilByBroker2(ByVal sumInsured As Decimal) As List(Of OffshorePerilServiceRow)
            Dim result As New List(Of OffshorePerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_PERIL WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshorePerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore peril extracts for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore peril reports on for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore peril posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore peril enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore peril screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore peril screens for sanction screening.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshorePerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
