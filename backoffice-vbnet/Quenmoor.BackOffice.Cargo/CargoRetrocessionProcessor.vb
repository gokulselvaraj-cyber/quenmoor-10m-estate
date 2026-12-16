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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo retrocession record as stored by the back office.</summary>
    Public Class CargoRetrocessionProcessorRow
        Public Property RetrocessionNo As String
        Public Property CargoRef As String
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean
        Public Property CreatedBy As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Cargo retrocession reports on once the treaty year rolls over.
    ''' </summary>
    Public Class CargoRetrocessionProcessor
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
        ''' Cargo retrocession reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession flags for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession enriches so finance can reconcile.
        ''' </summary>
        Public Function FindCargoRetrocessionOpen(ByVal countryCode As String) As List(Of CargoRetrocessionProcessorRow)
            Dim result As New List(Of CargoRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoRetrocessionByBroker(ByVal countryCode As String) As List(Of CargoRetrocessionProcessorRow)
            Dim result As New List(Of CargoRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession flags so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo retrocession archives for the claims handler queue.
        ''' </summary>
        Public Function FindCargoRetrocessionByStatus(ByVal cargoClass As String) As List(Of CargoRetrocessionProcessorRow)
            Dim result As New List(Of CargoRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo retrocession extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo retrocession re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoRetrocessionByBroker2(ByVal lienFlag As Boolean) As List(Of CargoRetrocessionProcessorRow)
            Dim result As New List(Of CargoRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo retrocession enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy3(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo retrocession validates for sanction screening.
        ''' </summary>
        Private Function ValidateRetrocessionNo2(ByVal rec As CargoRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo retrocession archives for the nightly close.
        ''' </summary>
        Public Function FindCargoRetrocessionByPeriod(ByVal portOfDischarge As String) As List(Of CargoRetrocessionProcessorRow)
            Dim result As New List(Of CargoRetrocessionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, CARGO_REF, COUNTRY_CODE, BROKER_REF, PORT_OF_DISCHARGE FROM dbo.CARGO_RETROCESSION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoRetrocessionProcessorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo retrocession archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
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
