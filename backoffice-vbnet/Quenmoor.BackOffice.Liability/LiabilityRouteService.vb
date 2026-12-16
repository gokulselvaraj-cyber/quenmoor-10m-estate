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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability route record as stored by the back office.</summary>
    Public Class LiabilityRouteServiceRow
        Public Property RouteNo As String
        Public Property LiabilityRef As String
        Public Property PerilCode As String
        Public Property BrokerRef As String
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability route approves for sanction screening.
    ''' </summary>
    Public Class LiabilityRouteService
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
        ''' Liability route reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route approves for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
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
        ''' Liability route posts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route approves for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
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
        ''' Liability route posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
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
        ''' Liability route loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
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
        ''' Liability route recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityRouteByStatus(ByVal liabilityRef As String) As List(Of LiabilityRouteServiceRow)
            Dim result As New List(Of LiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_ROUTE WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability route enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityRouteByStatus2(ByVal taxAmount As Decimal) As List(Of LiabilityRouteServiceRow)
            Dim result As New List(Of LiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability route approves for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityRouteByKey(ByVal taxAmount As Decimal) As List(Of LiabilityRouteServiceRow)
            Dim result As New List(Of LiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_ROUTE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability route screens when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityRouteByStatus3(ByVal contactEmail As String) As List(Of LiabilityRouteServiceRow)
            Dim result As New List(Of LiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_ROUTE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability route recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability route recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability route posts for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability route flags for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability route archives so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityRouteByPeriod(ByVal remarks As String) As List(Of LiabilityRouteServiceRow)
            Dim result As New List(Of LiabilityRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, LIABILITY_REF, PERIL_CODE, BROKER_REF, DEDUCTIBLE_AMOUNT FROM dbo.LIABILITY_ROUTE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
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
