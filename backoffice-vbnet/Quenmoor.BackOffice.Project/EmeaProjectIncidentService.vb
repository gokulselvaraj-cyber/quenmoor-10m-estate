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

    ''' <summary>Emea project incident record as stored by the back office.</summary>
    Public Class EmeaProjectIncidentServiceRow
        Public Property IncidentNo As String
        Public Property ProjectRef As String
        Public Property SumInsured As Decimal
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property GrossAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property Remarks As String
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Emea project incident reports on when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaProjectIncidentService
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
        ''' Emea project incident screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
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
        ''' Emea project incident posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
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
        ''' Emea project incident reports on for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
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
        ''' Emea project incident flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident posts for sanction screening.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project incident validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaProjectIncidentServiceRow) As List(Of String)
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
        ''' Emea project incident archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectIncidentByKey(ByVal remarks As String) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident enriches for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectIncidentOpen(ByVal grossAmount As Decimal) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaProjectIncidentByStatus(ByVal sumInsured As Decimal) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaProjectIncidentByBroker(ByVal grossWeightKg As Decimal) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project incident reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaProjectIncidentOpen2(ByVal containerCount As Integer) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaProjectIncidentOpen3(ByVal quantity As Integer) As List(Of EmeaProjectIncidentServiceRow)
            Dim result As New List(Of EmeaProjectIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, PROJECT_REF, SUM_INSURED, STATUS_CODE, QUANTITY FROM dbo.EMEA_PROJECT_INCIDENT WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project incident reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project incident allocates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
