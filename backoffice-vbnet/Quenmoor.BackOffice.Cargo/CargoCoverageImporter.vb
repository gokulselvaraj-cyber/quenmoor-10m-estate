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

    ''' <summary>Cargo coverage record as stored by the back office.</summary>
    Public Class CargoCoverageImporterRow
        Public Property CoverageNo As String
        Public Property CargoRef As String
        Public Property ContactEmail As String
        Public Property VesselName As String
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property CurrencyCode As String
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Cargo coverage reports on once the treaty year rolls over.
    ''' </summary>
    Public Class CargoCoverageImporter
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
        ''' Cargo coverage flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoCoverageImporterRow) As List(Of String)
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
        ''' Cargo coverage validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo coverage validates so finance can reconcile.
        ''' </summary>
        Public Function FindCargoCoverageByKey(ByVal currencyCode As String) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo coverage screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As CargoCoverageImporterRow) As List(Of String)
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
        ''' Cargo coverage validates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo coverage posts for the nightly close.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo coverage reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoCoverageByPeriod(ByVal containerCount As Integer) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo coverage reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoCoverageByBroker(ByVal cargoRef As String) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo coverage reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoCoverageByKey2(ByVal expiryDate As Date) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo coverage extracts for the nightly close.
        ''' </summary>
        Public Function FindCargoCoverageByBroker2(ByVal currencyCode As String) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo coverage flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoCoverageByKey3(ByVal currencyCode As String) As List(Of CargoCoverageImporterRow)
            Dim result As New List(Of CargoCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM dbo.CARGO_COVERAGE WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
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
