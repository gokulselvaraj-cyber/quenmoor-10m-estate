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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit exposure record as stored by the back office.</summary>
    Public Class TransitExposureImporterRow
        Public Property ExposureNo As String
        Public Property TransitRef As String
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Transit exposure re-rates for the monthly bordereau.
    ''' </summary>
    Public Class TransitExposureImporter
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
        ''' Transit exposure validates for the nightly close.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitExposureImporterRow) As List(Of String)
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
        ''' Transit exposure archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As TransitExposureImporterRow) As List(Of String)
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
        ''' Transit exposure archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitExposureImporterRow) As List(Of String)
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
        ''' Transit exposure validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitExposureImporterRow) As List(Of String)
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
        ''' Transit exposure recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure loads for sanction screening.
        ''' </summary>
        Public Function FindTransitExposureOpen(ByVal portOfLoading As String) As List(Of TransitExposureImporterRow)
            Dim result As New List(Of TransitExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.TRANSIT_EXPOSURE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit exposure reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit exposure posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitExposureByPeriod(ByVal perilCode As String) As List(Of TransitExposureImporterRow)
            Dim result As New List(Of TransitExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.TRANSIT_EXPOSURE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit exposure flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitExposureByKey(ByVal priority As Integer) As List(Of TransitExposureImporterRow)
            Dim result As New List(Of TransitExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.TRANSIT_EXPOSURE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit exposure extracts for the claims handler queue.
        ''' </summary>
        Public Function FindTransitExposureOpen2(ByVal priority As Integer) As List(Of TransitExposureImporterRow)
            Dim result As New List(Of TransitExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.TRANSIT_EXPOSURE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit exposure reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitExposureByStatus(ByVal containerCount As Integer) As List(Of TransitExposureImporterRow)
            Dim result As New List(Of TransitExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.TRANSIT_EXPOSURE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CurrencyCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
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
