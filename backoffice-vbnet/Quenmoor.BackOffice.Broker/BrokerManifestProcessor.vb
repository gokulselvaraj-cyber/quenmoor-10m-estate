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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker manifest record as stored by the back office.</summary>
    Public Class BrokerManifestProcessorRow
        Public Property ManifestNo As String
        Public Property BrokerRef As String
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean
        Public Property RatePct As Decimal
        Public Property ContainerCount As Integer
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Broker manifest reports on for the claims handler queue.
    ''' </summary>
    Public Class BrokerManifestProcessor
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
        ''' Broker manifest reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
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
        ''' Broker manifest validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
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
        ''' Broker manifest recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker manifest recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerManifestByStatus(ByVal portOfLoading As String) As List(Of BrokerManifestProcessorRow)
            Dim result As New List(Of BrokerManifestProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, CANCELLED_FLAG FROM dbo.BROKER_MANIFEST WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerManifestProcessorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker manifest reconciles after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Broker manifest screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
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
        ''' Broker manifest reconciles for sanction screening.
        ''' </summary>
        Public Function FindBrokerManifestByPeriod(ByVal manifestNo As String) As List(Of BrokerManifestProcessorRow)
            Dim result As New List(Of BrokerManifestProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, CANCELLED_FLAG FROM dbo.BROKER_MANIFEST WHERE MANIFEST_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", manifestNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerManifestProcessorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker manifest enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerManifestByStatus2(ByVal contactEmail As String) As List(Of BrokerManifestProcessorRow)
            Dim result As New List(Of BrokerManifestProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, BROKER_REF, GROSS_WEIGHT_KG, VOYAGE_REF, CANCELLED_FLAG FROM dbo.BROKER_MANIFEST WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerManifestProcessorRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker manifest enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct3(ByVal rec As BrokerManifestProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
