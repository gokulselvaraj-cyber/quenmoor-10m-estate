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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit rate record as stored by the back office.</summary>
    Public Class EmeaTransitRateServiceRow
        Public Property RateNo As String
        Public Property TransitRef As String
        Public Property CancelledFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String
        Public Property PerilCode As String
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Emea transit rate recalculates so finance can reconcile.
    ''' </summary>
    Public Class EmeaTransitRateService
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
        ''' Emea transit rate allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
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
        ''' Emea transit rate archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate screens for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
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
        ''' Emea transit rate enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate enriches for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitRateByKey(ByVal settlementDate As Date) As List(Of EmeaTransitRateServiceRow)
            Dim result As New List(Of EmeaTransitRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, CANCELLED_FLAG, GROSS_WEIGHT_KG, RATE_PCT FROM dbo.EMEA_TRANSIT_RATE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit rate flags for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea transit rate flags for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaTransitRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit rate recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitRateOpen(ByVal createdTs As DateTime) As List(Of EmeaTransitRateServiceRow)
            Dim result As New List(Of EmeaTransitRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, CANCELLED_FLAG, GROSS_WEIGHT_KG, RATE_PCT FROM dbo.EMEA_TRANSIT_RATE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit rate archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaTransitRateByBroker(ByVal rateNo As String) As List(Of EmeaTransitRateServiceRow)
            Dim result As New List(Of EmeaTransitRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, TRANSIT_REF, CANCELLED_FLAG, GROSS_WEIGHT_KG, RATE_PCT FROM dbo.EMEA_TRANSIT_RATE WHERE RATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", rateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit rate reverses for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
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
