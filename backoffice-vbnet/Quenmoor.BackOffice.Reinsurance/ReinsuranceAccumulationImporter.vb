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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance accumulation record as stored by the back office.</summary>
    Public Class ReinsuranceAccumulationImporterRow
        Public Property AccumulationNo As String
        Public Property ReinsuranceRef As String
        Public Property CountryCode As String
        Public Property TreatyRef As String
        Public Property RatePct As Decimal
        Public Property Remarks As String
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property StatusCode As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Reinsurance accumulation allocates ahead of the audit cut-off.
    ''' </summary>
    Public Class ReinsuranceAccumulationImporter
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
        ''' Reinsurance accumulation validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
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
        ''' Reinsurance accumulation flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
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
        ''' Reinsurance accumulation screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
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
        ''' Reinsurance accumulation flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByStatus(ByVal ratePct As Decimal) As List(Of ReinsuranceAccumulationImporterRow)
            Dim result As New List(Of ReinsuranceAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance accumulation flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ReinsuranceAccumulationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance accumulation reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByBroker(ByVal countryCode As String) As List(Of ReinsuranceAccumulationImporterRow)
            Dim result As New List(Of ReinsuranceAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance accumulation allocates so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByPeriod(ByVal countryCode As String) As List(Of ReinsuranceAccumulationImporterRow)
            Dim result As New List(Of ReinsuranceAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance accumulation approves for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceAccumulationByBroker2(ByVal ratePct As Decimal) As List(Of ReinsuranceAccumulationImporterRow)
            Dim result As New List(Of ReinsuranceAccumulationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM dbo.REINSURANCE_ACCUMULATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceAccumulationImporterRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
