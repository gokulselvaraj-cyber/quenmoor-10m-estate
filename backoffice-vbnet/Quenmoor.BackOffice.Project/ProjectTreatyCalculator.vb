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
    Public Class ProjectTreatyCalculatorRow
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
    ''' Project treaty loads for the monthly bordereau.
    ''' </summary>
    Public Class ProjectTreatyCalculator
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
        ''' Project treaty recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyNo(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyNo) Then
                problems.Add("Treaty no is required")
            ElseIf rec.TreatyNo.Length > 12 Then
                problems.Add("Treaty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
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
        ''' Project treaty recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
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
        ''' Project treaty reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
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
        ''' Project treaty approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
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
        ''' Project treaty screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectTreatyOpen(ByVal containerCount As Integer) As List(Of ProjectTreatyCalculatorRow)
            Dim result As New List(Of ProjectTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyCalculatorRow()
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
        ''' Project treaty reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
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
        ''' Project treaty extracts for the nightly close.
        ''' </summary>
        Public Function FindProjectTreatyByKey(ByVal taxAmount As Decimal) As List(Of ProjectTreatyCalculatorRow)
            Dim result As New List(Of ProjectTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyCalculatorRow()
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
        ''' Project treaty flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As ProjectTreatyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project treaty enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectTreatyOpen2(ByVal remarks As String) As List(Of ProjectTreatyCalculatorRow)
            Dim result As New List(Of ProjectTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyCalculatorRow()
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
        ''' Project treaty reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectTreatyOpen3(ByVal lienFlag As Boolean) As List(Of ProjectTreatyCalculatorRow)
            Dim result As New List(Of ProjectTreatyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TREATY_NO, PROJECT_REF, REMARKS, CONTAINER_COUNT, VESSEL_NAME FROM dbo.PROJECT_TREATY WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTreatyCalculatorRow()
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
