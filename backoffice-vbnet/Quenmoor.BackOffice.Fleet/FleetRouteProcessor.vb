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

    ''' <summary>Fleet route record as stored by the back office.</summary>
    Public Class FleetRouteProcessorRow
        Public Property RouteNo As String
        Public Property FleetRef As String
        Public Property Quantity As Integer
        Public Property TreatyRef As String
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet route approves when the surveyor report arrives.
    ''' </summary>
    Public Class FleetRouteProcessor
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
        ''' Fleet route reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetRouteProcessorRow) As List(Of String)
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
        ''' Fleet route flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route flags so finance can reconcile.
        ''' </summary>
        Public Function FindFleetRouteByPeriod(ByVal routeNo As String) As List(Of FleetRouteProcessorRow)
            Dim result As New List(Of FleetRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM dbo.FLEET_ROUTE WHERE ROUTE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", routeNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet route reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetRouteOpen(ByVal taxAmount As Decimal) As List(Of FleetRouteProcessorRow)
            Dim result As New List(Of FleetRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM dbo.FLEET_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet route validates for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet route recalculates for sanction screening.
        ''' </summary>
        Public Function FindFleetRouteByBroker(ByVal taxAmount As Decimal) As List(Of FleetRouteProcessorRow)
            Dim result As New List(Of FleetRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM dbo.FLEET_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet route archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRouteNo2(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet route extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As FleetRouteProcessorRow) As List(Of String)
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
        ''' Fleet route reverses for the nightly close.
        ''' </summary>
        Public Function FindFleetRouteByStatus(ByVal deductibleAmount As Decimal) As List(Of FleetRouteProcessorRow)
            Dim result As New List(Of FleetRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, FLEET_REF, QUANTITY, TREATY_REF, BROKER_REF FROM dbo.FLEET_ROUTE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet route reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
