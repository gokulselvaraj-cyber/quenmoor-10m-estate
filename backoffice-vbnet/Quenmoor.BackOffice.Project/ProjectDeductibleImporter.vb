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

    ''' <summary>Project deductible record as stored by the back office.</summary>
    Public Class ProjectDeductibleImporterRow
        Public Property DeductibleNo As String
        Public Property ProjectRef As String
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property VesselName As String
        Public Property RatePct As Decimal
        Public Property Quantity As Integer
        Public Property CreatedBy As String
        Public Property CreatedTs As DateTime
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property PortOfLoading As String
        Public Property LineCount As Integer
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Project deductible validates before it reaches the ledger.
    ''' </summary>
    Public Class ProjectDeductibleImporter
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
        ''' Project deductible flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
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
        ''' Project deductible loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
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
        ''' Project deductible re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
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
        ''' Project deductible reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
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
        ''' Project deductible loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible loads when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectDeductibleOpen(ByVal createdBy As String) As List(Of ProjectDeductibleImporterRow)
            Dim result As New List(Of ProjectDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM dbo.PROJECT_DEDUCTIBLE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project deductible reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project deductible validates for the nightly close.
        ''' </summary>
        Public Function FindProjectDeductibleByStatus(ByVal perilCode As String) As List(Of ProjectDeductibleImporterRow)
            Dim result As New List(Of ProjectDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM dbo.PROJECT_DEDUCTIBLE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project deductible validates for sanction screening.
        ''' </summary>
        Public Function FindProjectDeductibleByBroker(ByVal portOfLoading As String) As List(Of ProjectDeductibleImporterRow)
            Dim result As New List(Of ProjectDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM dbo.PROJECT_DEDUCTIBLE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project deductible posts for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectDeductibleByPeriod(ByVal projectRef As String) As List(Of ProjectDeductibleImporterRow)
            Dim result As New List(Of ProjectDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM dbo.PROJECT_DEDUCTIBLE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
                            rec.VesselName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project deductible validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As ProjectDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project deductible re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectDeductibleByBroker2(ByVal brokerRef As String) As List(Of ProjectDeductibleImporterRow)
            Dim result As New List(Of ProjectDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM dbo.PROJECT_DEDUCTIBLE WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.GrossAmount = rdr.GetDecimal(3)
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
