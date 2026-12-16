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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project exposure record as stored by the back office.</summary>
    Public Class ProjectExposureServiceRow
        Public Property ExposureNo As String
        Public Property ProjectRef As String
        Public Property GrossWeightKg As Decimal
        Public Property CurrencyCode As String
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property CargoClass As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Project exposure reverses for sanction screening.
    ''' </summary>
    Public Class ProjectExposureService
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
        ''' Project exposure allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectExposureServiceRow) As List(Of String)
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
        ''' Project exposure archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure validates for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectExposureServiceRow) As List(Of String)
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
        ''' Project exposure posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass3(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure flags for sanction screening.
        ''' </summary>
        Public Function FindProjectExposureOpen(ByVal exposureNo As String) As List(Of ProjectExposureServiceRow)
            Dim result As New List(Of ProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM dbo.PROJECT_EXPOSURE WHERE EXPOSURE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exposureNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exposure extracts for the nightly close.
        ''' </summary>
        Public Function FindProjectExposureByKey(ByVal exposureNo As String) As List(Of ProjectExposureServiceRow)
            Dim result As New List(Of ProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM dbo.PROJECT_EXPOSURE WHERE EXPOSURE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", exposureNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exposure posts for the nightly close.
        ''' </summary>
        Public Function FindProjectExposureOpen2(ByVal createdTs As DateTime) As List(Of ProjectExposureServiceRow)
            Dim result As New List(Of ProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM dbo.PROJECT_EXPOSURE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project exposure extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project exposure posts for the claims handler queue.
        ''' </summary>
        Public Function FindProjectExposureOpen3(ByVal updatedTs As DateTime) As List(Of ProjectExposureServiceRow)
            Dim result As New List(Of ProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM dbo.PROJECT_EXPOSURE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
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
