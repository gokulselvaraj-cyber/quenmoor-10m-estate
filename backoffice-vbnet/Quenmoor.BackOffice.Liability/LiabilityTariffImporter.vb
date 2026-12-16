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

    ''' <summary>Liability tariff record as stored by the back office.</summary>
    Public Class LiabilityTariffImporterRow
        Public Property TariffNo As String
        Public Property LiabilityRef As String
        Public Property LienFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property ContainerCount As Integer
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Liability tariff loads for the nightly close.
    ''' </summary>
    Public Class LiabilityTariffImporter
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
        ''' Liability tariff loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff approves for the nightly close.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff posts before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityTariffByStatus(ByVal currencyCode As String) As List(Of LiabilityTariffImporterRow)
            Dim result As New List(Of LiabilityTariffImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.LIABILITY_TARIFF WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTariffImporterRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability tariff enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff reverses before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability tariff flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability tariff allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityTariffOpen(ByVal portOfLoading As String) As List(Of LiabilityTariffImporterRow)
            Dim result As New List(Of LiabilityTariffImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.LIABILITY_TARIFF WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTariffImporterRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability tariff reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability tariff re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityTariffByKey(ByVal updatedTs As DateTime) As List(Of LiabilityTariffImporterRow)
            Dim result As New List(Of LiabilityTariffImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.LIABILITY_TARIFF WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTariffImporterRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability tariff reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability tariff extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff approves so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Liability tariff recalculates for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName3(ByVal rec As LiabilityTariffImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability tariff loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityTariffByStatus2(ByVal lienFlag As Boolean) As List(Of LiabilityTariffImporterRow)
            Dim result As New List(Of LiabilityTariffImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.LIABILITY_TARIFF WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTariffImporterRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability tariff flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityTariffByKey2(ByVal tariffNo As String) As List(Of LiabilityTariffImporterRow)
            Dim result As New List(Of LiabilityTariffImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.LIABILITY_TARIFF WHERE TARIFF_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", tariffNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityTariffImporterRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
