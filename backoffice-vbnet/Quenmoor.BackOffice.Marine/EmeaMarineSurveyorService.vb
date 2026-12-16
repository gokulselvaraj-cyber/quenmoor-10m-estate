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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Emea marine surveyor record as stored by the back office.</summary>
    Public Class EmeaMarineSurveyorServiceRow
        Public Property SurveyorNo As String
        Public Property MarineRef As String
        Public Property CurrencyCode As String
        Public Property VesselName As String
        Public Property NetAmount As Decimal
        Public Property CreatedBy As String
        Public Property GrossWeightKg As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Emea marine surveyor posts for the claims handler queue.
    ''' </summary>
    Public Class EmeaMarineSurveyorService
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
        ''' Emea marine surveyor flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor posts for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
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
        ''' Emea marine surveyor recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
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
        ''' Emea marine surveyor reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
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
        ''' Emea marine surveyor extracts for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor loads for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine surveyor validates for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine surveyor recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorByBroker(ByVal surveyorRef As String) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorOpen(ByVal grossWeightKg As Decimal) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea marine surveyor reconciles after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorByStatus(ByVal netAmount As Decimal) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor extracts so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorOpen2(ByVal reserveAmount As Decimal) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorByStatus2(ByVal marineRef As String) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine surveyor validates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorByStatus3(ByVal deductibleAmount As Decimal) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine surveyor reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaMarineSurveyorServiceRow) As List(Of String)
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
        ''' Emea marine surveyor validates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaMarineSurveyorOpen3(ByVal deductibleAmount As Decimal) As List(Of EmeaMarineSurveyorServiceRow)
            Dim result As New List(Of EmeaMarineSurveyorServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, MARINE_REF, CURRENCY_CODE, VESSEL_NAME, NET_AMOUNT FROM dbo.EMEA_MARINE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineSurveyorServiceRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.NetAmount = rdr.GetDecimal(4)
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
