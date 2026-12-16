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

    ''' <summary>Emea hull cession record as stored by the back office.</summary>
    Public Class EmeaHullCessionServiceRow
        Public Property CessionNo As String
        Public Property HullRef As String
        Public Property CurrencyCode As String
        Public Property DeductibleAmount As Decimal
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea hull cession reverses after the broker amends the slip.
    ''' </summary>
    Public Class EmeaHullCessionService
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
        ''' Emea hull cession reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 10 Then
                problems.Add("Hull ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession archives for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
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
        ''' Emea hull cession reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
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
        ''' Emea hull cession loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCessionNo2(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession recalculates for the nightly close.
        ''' </summary>
        Public Function FindEmeaHullCessionByBroker(ByVal grossAmount As Decimal) As List(Of EmeaHullCessionServiceRow)
            Dim result As New List(Of EmeaHullCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, BROKER_REF FROM dbo.EMEA_HULL_CESSION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull cession screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull cession reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaHullCessionByBroker2(ByVal containerCount As Integer) As List(Of EmeaHullCessionServiceRow)
            Dim result As New List(Of EmeaHullCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, BROKER_REF FROM dbo.EMEA_HULL_CESSION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull cession reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaHullCessionByStatus(ByVal hullRef As String) As List(Of EmeaHullCessionServiceRow)
            Dim result As New List(Of EmeaHullCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, BROKER_REF FROM dbo.EMEA_HULL_CESSION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull cession extracts for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaHullCessionByPeriod(ByVal reserveAmount As Decimal) As List(Of EmeaHullCessionServiceRow)
            Dim result As New List(Of EmeaHullCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, BROKER_REF FROM dbo.EMEA_HULL_CESSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull cession posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaHullCessionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull cession reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullCessionByPeriod2(ByVal treatyRef As String) As List(Of EmeaHullCessionServiceRow)
            Dim result As New List(Of EmeaHullCessionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, HULL_REF, CURRENCY_CODE, DEDUCTIBLE_AMOUNT, BROKER_REF FROM dbo.EMEA_HULL_CESSION WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullCessionServiceRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
