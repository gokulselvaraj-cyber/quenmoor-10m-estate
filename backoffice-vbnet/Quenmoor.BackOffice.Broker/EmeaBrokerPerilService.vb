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

    ''' <summary>Emea broker peril record as stored by the back office.</summary>
    Public Class EmeaBrokerPerilServiceRow
        Public Property PerilNo As String
        Public Property BrokerRef As String
        Public Property VesselName As String
        Public Property GrossWeightKg As Decimal
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property NetAmount As Decimal
        Public Property Remarks As String
        Public Property StatusCode As String
        Public Property SurveyorRef As String
        Public Property EffectiveDate As Date
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea broker peril archives ahead of the audit cut-off.
    ''' </summary>
    Public Class EmeaBrokerPerilService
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
        ''' Emea broker peril extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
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
        ''' Emea broker peril allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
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
        ''' Emea broker peril archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea broker peril re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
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
        ''' Emea broker peril validates for the nightly close.
        ''' </summary>
        Public Function FindEmeaBrokerPerilByPeriod(ByVal effectiveDate As Date) As List(Of EmeaBrokerPerilServiceRow)
            Dim result As New List(Of EmeaBrokerPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, BROKER_REF, VESSEL_NAME, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.EMEA_BROKER_PERIL WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker peril validates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaBrokerPerilByStatus(ByVal perilNo As String) As List(Of EmeaBrokerPerilServiceRow)
            Dim result As New List(Of EmeaBrokerPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, BROKER_REF, VESSEL_NAME, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.EMEA_BROKER_PERIL WHERE PERIL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker peril screens for the nightly close.
        ''' </summary>
        Public Function FindEmeaBrokerPerilByBroker(ByVal statusCode As String) As List(Of EmeaBrokerPerilServiceRow)
            Dim result As New List(Of EmeaBrokerPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, BROKER_REF, VESSEL_NAME, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.EMEA_BROKER_PERIL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaBrokerPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea broker peril reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaBrokerPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
