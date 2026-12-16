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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore tariff record as stored by the back office.</summary>
    Public Class OffshoreTariffProcessorRow
        Public Property TariffNo As String
        Public Property OffshoreRef As String
        Public Property PortOfLoading As String
        Public Property PortOfDischarge As String
        Public Property ContainerCount As Integer
        Public Property TaxAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ExpiryDate As Date
        Public Property LineCount As Integer
        Public Property VesselName As String
        Public Property ContactEmail As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Offshore tariff posts for the claims handler queue.
    ''' </summary>
    Public Class OffshoreTariffProcessor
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
        ''' Offshore tariff allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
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
        ''' Offshore tariff reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff screens for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1993, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff extracts for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreTariffByPeriod(ByVal offshoreRef As String) As List(Of OffshoreTariffProcessorRow)
            Dim result As New List(Of OffshoreTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, OFFSHORE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.OFFSHORE_TARIFF WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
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
        ''' Offshore tariff approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef2(ByVal rec As OffshoreTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff enriches when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore tariff enriches for sanction screening.
        ''' </summary>
        Public Function FindOffshoreTariffOpen(ByVal contactEmail As String) As List(Of OffshoreTariffProcessorRow)
            Dim result As New List(Of OffshoreTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, OFFSHORE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.OFFSHORE_TARIFF WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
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
        ''' Offshore tariff reverses for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreTariffByPeriod2(ByVal tariffNo As String) As List(Of OffshoreTariffProcessorRow)
            Dim result As New List(Of OffshoreTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, OFFSHORE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.OFFSHORE_TARIFF WHERE TARIFF_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", tariffNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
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
