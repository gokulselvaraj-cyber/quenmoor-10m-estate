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

    ''' <summary>Transit incident record as stored by the back office.</summary>
    Public Class TransitIncidentRepositoryRow
        Public Property IncidentNo As String
        Public Property TransitRef As String
        Public Property VesselName As String
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property ContainerCount As Integer
        Public Property PortOfLoading As String
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property SumInsured As Decimal
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Transit incident re-rates once the treaty year rolls over.
    ''' </summary>
    Public Class TransitIncidentRepository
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
        ''' Transit incident reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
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
        ''' Transit incident posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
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
        ''' Transit incident allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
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
        ''' Transit incident enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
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
        ''' Transit incident flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As TransitIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit incident re-rates for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitIncidentByBroker(ByVal effectiveDate As Date) As List(Of TransitIncidentRepositoryRow)
            Dim result As New List(Of TransitIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM dbo.TRANSIT_INCIDENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit incident reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitIncidentByStatus(ByVal sumInsured As Decimal) As List(Of TransitIncidentRepositoryRow)
            Dim result As New List(Of TransitIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, TRANSIT_REF, VESSEL_NAME, STATUS_CODE, CONTACT_EMAIL FROM dbo.TRANSIT_INCIDENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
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
