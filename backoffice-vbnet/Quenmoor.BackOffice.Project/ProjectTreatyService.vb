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

    ''' <summary>Project treaty record as stored by the back office.</summary>
    Public Class ProjectTreatyServiceRow
        Public Property TreatyNo As String
        Public Property ProjectRef As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property VesselName As String
        Public Property CountryCode As String
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property TaxAmount As Decimal
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Project treaty archives before it reaches the ledger.
    ''' </summary>
    Public Class ProjectTreatyService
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
        ''' Project treaty screens for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty screens for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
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
        ''' Project treaty validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty screens for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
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
        ''' Project treaty posts for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectTreatyByPeriod(ByVal countryCode As String) As List(Of ProjectTreatyServiceRow)
            Dim result As New List(Of ProjectTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project treaty enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyNo2(ByVal rec As ProjectTreatyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project treaty recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project treaty reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectTreatyByKey(ByVal countryCode As String) As List(Of ProjectTreatyServiceRow)
            Dim result As New List(Of ProjectTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project treaty re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectTreatyOpen(ByVal taxAmount As Decimal) As List(Of ProjectTreatyServiceRow)
            Dim result As New List(Of ProjectTreatyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyServiceRow()
                            rec.TreatyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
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
