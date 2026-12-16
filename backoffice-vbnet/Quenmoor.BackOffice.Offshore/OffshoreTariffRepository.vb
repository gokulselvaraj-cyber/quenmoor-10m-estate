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
    Public Class OffshoreTariffRepositoryRow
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
    ''' Offshore tariff enriches for sanction screening.
    ''' </summary>
    Public Class OffshoreTariffRepository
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
        ''' Offshore tariff screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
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
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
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
        ''' Offshore tariff extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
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
        ''' Offshore tariff re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff archives for sanction screening.
        ''' </summary>
        Public Function FindOffshoreTariffByBroker(ByVal containerCount As Integer) As List(Of OffshoreTariffRepositoryRow)
            Dim result As New List(Of OffshoreTariffRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, OFFSHORE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.OFFSHORE_TARIFF WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreTariffRepositoryRow()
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
        ''' Offshore tariff re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreTariffByPeriod(ByVal portOfLoading As String) As List(Of OffshoreTariffRepositoryRow)
            Dim result As New List(Of OffshoreTariffRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, OFFSHORE_REF, PORT_OF_LOADING, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM dbo.OFFSHORE_TARIFF WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreTariffRepositoryRow()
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
        ''' Offshore tariff reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore tariff archives for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As OffshoreTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
