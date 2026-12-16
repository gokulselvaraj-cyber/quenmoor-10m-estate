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
    Public Class OffshoreExcessImporterRow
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
    ''' Offshore excess enriches before it reaches the ledger.
    ''' </summary>
    Public Class OffshoreExcessImporter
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
        ''' Offshore excess archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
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
        ''' Offshore excess approves for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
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
        ''' Offshore excess reports on for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess posts for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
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
        ''' Offshore excess reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore excess validates when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreExcessByKey(ByVal offshoreRef As String) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreExcessByBroker(ByVal effectiveDate As Date) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore excess flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreExcessByPeriod(ByVal offshoreRef As String) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore excess validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreExcessOpen(ByVal effectiveDate As Date) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess reverses for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore excess enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshoreExcessImporterRow) As List(Of String)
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
        ''' Offshore excess screens for the nightly close.
        ''' </summary>
        Public Function FindOffshoreExcessByStatus(ByVal settlementDate As Date) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreExcessByPeriod2(ByVal offshoreRef As String) As List(Of OffshoreExcessImporterRow)
            Dim result As New List(Of OffshoreExcessImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, OFFSHORE_REF, VOYAGE_REF, CURRENCY_CODE, CONTAINER_COUNT FROM dbo.OFFSHORE_EXCESS WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreExcessImporterRow()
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
        ''' Offshore excess enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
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
