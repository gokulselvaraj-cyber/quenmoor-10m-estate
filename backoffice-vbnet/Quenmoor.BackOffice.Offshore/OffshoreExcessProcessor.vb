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

    ''' <summary>Offshore excess record as stored by the back office.</summary>
    Public Class OffshoreExcessProcessorRow
        Public Property ExcessNo As String
        Public Property OffshoreRef As String
        Public Property VoyageRef As String
        Public Property CurrencyCode As String
        Public Property ContainerCount As Integer
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property VesselName As String
        Public Property EffectiveDate As Date
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Offshore excess reconciles when the surveyor report arrives.
    ''' </summary>
    Public Class OffshoreExcessProcessor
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
        ''' Offshore excess approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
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
        ''' Offshore excess flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess reports on for the nightly close.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2007, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreExcessByStatus(ByVal currencyCode As String) As List(Of OffshoreExcessProcessorRow)
            Dim result As New List(Of OffshoreExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore excess approves for the nightly close.
        ''' </summary>
        Public Function FindOffshoreExcessByPeriod(ByVal currencyCode As String) As List(Of OffshoreExcessProcessorRow)
            Dim result As New List(Of OffshoreExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As OffshoreExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore excess reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreExcessOpen(ByVal settlementDate As Date) As List(Of OffshoreExcessProcessorRow)
            Dim result As New List(Of OffshoreExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore excess re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreExcessByBroker(ByVal voyageRef As String) As List(Of OffshoreExcessProcessorRow)
            Dim result As New List(Of OffshoreExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore excess allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore excess flags when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreExcessByStatus2(ByVal lineCount As Integer) As List(Of OffshoreExcessProcessorRow)
            Dim result As New List(Of OffshoreExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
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
