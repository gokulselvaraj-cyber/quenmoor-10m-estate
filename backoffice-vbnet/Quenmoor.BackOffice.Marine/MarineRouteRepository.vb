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
    Public Class MarineRouteRepositoryRow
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
    ''' Marine route posts once the treaty year rolls over.
    ''' </summary>
    Public Class MarineRouteRepository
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
        ''' Marine route flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route approves for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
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
        ''' Marine route enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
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
        ''' Marine route enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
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
        ''' Marine route enriches for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine route extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route extracts for the nightly close.
        ''' </summary>
        Public Function FindMarineRouteByKey(ByVal settlementDate As Date) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route posts for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineRouteByPeriod(ByVal marineRef As String) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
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
        ''' Marine route re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindMarineRouteByPeriod2(ByVal grossAmount As Decimal) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route enriches so finance can reconcile.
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
        ''' Marine route validates for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineRouteByPeriod3(ByVal netAmount As Decimal) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route validates for sanction screening.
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

        ''' <summary>
        ''' Marine route approves before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineRouteByBroker(ByVal effectiveDate As Date) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine route flags for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine route allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineRouteByBroker2(ByVal netAmount As Decimal) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineRouteByBroker3(ByVal createdBy As String) As List(Of MarineRouteRepositoryRow)
            Dim result As New List(Of MarineRouteRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, MARINE_REF, SUM_INSURED, VOYAGE_REF, SETTLEMENT_DATE FROM dbo.MARINE_ROUTE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineRouteRepositoryRow()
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
        ''' Marine route extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRouteNo2(ByVal rec As MarineRouteRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
