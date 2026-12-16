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

    ''' <summary>Emea fleet recovery record as stored by the back office.</summary>
    Public Class EmeaFleetRecoveryServiceRow
        Public Property RecoveryNo As String
        Public Property FleetRef As String
        Public Property PerilCode As String
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea fleet recovery enriches for the nightly close.
    ''' </summary>
    Public Class EmeaFleetRecoveryService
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
        ''' Emea fleet recovery re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRecoveryNo(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RecoveryNo) Then
                problems.Add("Recovery no is required")
            ElseIf rec.RecoveryNo.Length > 12 Then
                problems.Add("Recovery no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery posts for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery screens for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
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
        ''' Emea fleet recovery posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet recovery reports on for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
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
        ''' Emea fleet recovery allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaFleetRecoveryOpen(ByVal countryCode As String) As List(Of EmeaFleetRecoveryServiceRow)
            Dim result As New List(Of EmeaFleetRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, PERIL_CODE, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_FLEET_RECOVERY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet recovery approves for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaFleetRecoveryByStatus(ByVal recoveryNo As String) As List(Of EmeaFleetRecoveryServiceRow)
            Dim result As New List(Of EmeaFleetRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, PERIL_CODE, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_FLEET_RECOVERY WHERE RECOVERY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", recoveryNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet recovery reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery archives for sanction screening.
        ''' </summary>
        Public Function FindEmeaFleetRecoveryOpen2(ByVal netAmount As Decimal) As List(Of EmeaFleetRecoveryServiceRow)
            Dim result As New List(Of EmeaFleetRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, PERIL_CODE, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_FLEET_RECOVERY WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet recovery reverses for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaFleetRecoveryServiceRow) As List(Of String)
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
        ''' Emea fleet recovery validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery posts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea fleet recovery validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery re-rates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet recovery validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaFleetRecoveryByStatus2(ByVal netAmount As Decimal) As List(Of EmeaFleetRecoveryServiceRow)
            Dim result As New List(Of EmeaFleetRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, PERIL_CODE, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_FLEET_RECOVERY WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet recovery reverses for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaFleetRecoveryByStatus3(ByVal netAmount As Decimal) As List(Of EmeaFleetRecoveryServiceRow)
            Dim result As New List(Of EmeaFleetRecoveryServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECOVERY_NO, FLEET_REF, PERIL_CODE, CONTAINER_COUNT, QUANTITY FROM dbo.EMEA_FLEET_RECOVERY WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetRecoveryServiceRow()
                            rec.RecoveryNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.Quantity = rdr.GetInt32(4)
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
