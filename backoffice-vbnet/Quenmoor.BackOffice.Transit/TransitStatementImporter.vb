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

    ''' <summary>Transit statement record as stored by the back office.</summary>
    Public Class TransitStatementImporterRow
        Public Property StatementNo As String
        Public Property TransitRef As String
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property CancelledFlag As Boolean
        Public Property PerilCode As String
        Public Property VesselName As String
        Public Property GrossAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property ContainerCount As Integer
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Transit statement posts ahead of the audit cut-off.
    ''' </summary>
    Public Class TransitStatementImporter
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
        ''' Transit statement flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement posts for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitStatementImporterRow) As List(Of String)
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
        ''' Transit statement posts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitStatementImporterRow) As List(Of String)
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
        ''' Transit statement validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitStatementImporterRow) As List(Of String)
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
        ''' Transit statement approves for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindTransitStatementByKey(ByVal grossWeightKg As Decimal) As List(Of TransitStatementImporterRow)
            Dim result As New List(Of TransitStatementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM dbo.TRANSIT_STATEMENT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitStatementImporterRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit statement screens when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitStatementByBroker(ByVal containerCount As Integer) As List(Of TransitStatementImporterRow)
            Dim result As New List(Of TransitStatementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, TRANSIT_REF, PORT_OF_DISCHARGE, COUNTRY_CODE, BROKER_REF FROM dbo.TRANSIT_STATEMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitStatementImporterRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit statement reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement flags for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As TransitStatementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit statement screens once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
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
