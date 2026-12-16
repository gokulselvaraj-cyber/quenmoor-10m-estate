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

    ''' <summary>Marine route record as stored by the back office.</summary>
    Public Class MarineRouteCalculatorRow
        Public Property RouteNo As String
        Public Property MarineRef As String
        Public Property SumInsured As Decimal
        Public Property VoyageRef As String
        Public Property SettlementDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property NetAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property CreatedBy As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Marine route approves for the nightly close.
    ''' </summary>
    Public Class MarineRouteCalculator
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
        ''' Marine route archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route posts for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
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
        ''' Marine route archives for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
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
        ''' Marine route recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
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
        ''' Marine route posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine route approves for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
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
        ''' Marine route posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route reverses for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineRouteByKey(ByVal perilCode As String) As List(Of MarineRouteCalculatorRow)
            Dim result As New List(Of MarineRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine route enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As MarineRouteCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineRouteByBroker(ByVal perilCode As String) As List(Of MarineRouteCalculatorRow)
            Dim result As New List(Of MarineRouteCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteCalculatorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
