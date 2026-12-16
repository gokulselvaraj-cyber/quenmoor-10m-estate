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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance route record as stored by the back office.</summary>
    Public Class ReinsuranceRouteProcessorRow
        Public Property RouteNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedBy As String
        Public Property TaxAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property Remarks As String
        Public Property VesselName As String
        Public Property Quantity As Integer
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance route reports on for the monthly bordereau.
    ''' </summary>
    Public Class ReinsuranceRouteProcessor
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
        ''' Reinsurance route enriches for sanction screening.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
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
        ''' Reinsurance route recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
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
        ''' Reinsurance route archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route allocates for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route validates for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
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
        ''' Reinsurance route flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route flags for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceRouteByStatus(ByVal ratePct As Decimal) As List(Of ReinsuranceRouteProcessorRow)
            Dim result As New List(Of ReinsuranceRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.REINSURANCE_ROUTE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance route validates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance route archives for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Reinsurance route screens so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceRouteByBroker(ByVal ratePct As Decimal) As List(Of ReinsuranceRouteProcessorRow)
            Dim result As New List(Of ReinsuranceRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.REINSURANCE_ROUTE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance route re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks3(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceRouteByBroker2(ByVal remarks As String) As List(Of ReinsuranceRouteProcessorRow)
            Dim result As New List(Of ReinsuranceRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.REINSURANCE_ROUTE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance route screens after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance route extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ReinsuranceRouteProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance route posts for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceRouteByPeriod(ByVal vesselName As String) As List(Of ReinsuranceRouteProcessorRow)
            Dim result As New List(Of ReinsuranceRouteProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM dbo.REINSURANCE_ROUTE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceRouteProcessorRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
