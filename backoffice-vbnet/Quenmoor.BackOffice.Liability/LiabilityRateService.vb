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

    ''' <summary>Liability rate record as stored by the back office.</summary>
    Public Class LiabilityRateServiceRow
        Public Property RateNo As String
        Public Property LiabilityRef As String
        Public Property VesselName As String
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property ContactEmail As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability rate approves for the claims handler queue.
    ''' </summary>
    Public Class LiabilityRateService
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
        ''' Liability rate screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate validates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate posts for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityRateServiceRow) As List(Of String)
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
        ''' Liability rate validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As LiabilityRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability rate re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityRateServiceRow) As List(Of String)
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
        ''' Liability rate extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityRateServiceRow) As List(Of String)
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
        ''' Liability rate reverses for the nightly close.
        ''' </summary>
        Public Function FindLiabilityRateByBroker(ByVal netAmount As Decimal) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability rate validates so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityRateByPeriod(ByVal vesselName As String) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityRateByBroker2(ByVal vesselName As String) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate posts after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityRateByKey(ByVal ratePct As Decimal) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate flags for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability rate extracts for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability rate reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability rate flags after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityRateByBroker3(ByVal vesselName As String) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability rate approves for the nightly close.
        ''' </summary>
        Public Function FindLiabilityRateByBroker4(ByVal updatedTs As DateTime) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability rate extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityRateByBroker5(ByVal vesselName As String) As List(Of LiabilityRateServiceRow)
            Dim result As New List(Of LiabilityRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM dbo.LIABILITY_RATE WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
