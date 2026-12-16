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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage route record as stored by the back office.</summary>
    Public Class StorageRouteRepositoryRow
        Public Property RouteNo As String
        Public Property StorageRef As String
        Public Property GrossAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property SumInsured As Decimal
        Public Property CountryCode As String
        Public Property GrossWeightKg As Decimal
        Public Property SettlementDate As Date
        Public Property CargoClass As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Storage route posts once the treaty year rolls over.
    ''' </summary>
    Public Class StorageRouteRepository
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
        ''' Storage route posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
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
        ''' Storage route reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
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
        ''' Storage route archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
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
        ''' Storage route re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route archives before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageRouteByBroker(ByVal storageRef As String) As List(Of StorageRouteRepositoryRow)
            Dim result As New List(Of StorageRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM dbo.STORAGE_ROUTE WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRouteRepositoryRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage route re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage route reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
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
        ''' Storage route loads for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage route screens for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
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
        ''' Storage route re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageRouteByStatus(ByVal routeNo As String) As List(Of StorageRouteRepositoryRow)
            Dim result As New List(Of StorageRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM dbo.STORAGE_ROUTE WHERE ROUTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", routeNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRouteRepositoryRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage route reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageRouteByKey(ByVal grossAmount As Decimal) As List(Of StorageRouteRepositoryRow)
            Dim result As New List(Of StorageRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM dbo.STORAGE_ROUTE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRouteRepositoryRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage route loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount3(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage route recalculates ahead of the audit cut-off.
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
        ''' Storage route loads for the nightly close.
        ''' </summary>
        Public Function FindStorageRouteByPeriod(ByVal brokerRef As String) As List(Of StorageRouteRepositoryRow)
            Dim result As New List(Of StorageRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM dbo.STORAGE_ROUTE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRouteRepositoryRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage route recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As StorageRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
