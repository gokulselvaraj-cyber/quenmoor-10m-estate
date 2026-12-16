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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine limit record as stored by the back office.</summary>
    Public Class MarineLimitImporterRow
        Public Property LimitNo As String
        Public Property MarineRef As String
        Public Property PortOfLoading As String
        Public Property BrokerRef As String
        Public Property TreatyRef As String
        Public Property Remarks As String
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property InsuredName As String
        Public Property VesselName As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Marine limit archives after the broker amends the slip.
    ''' </summary>
    Public Class MarineLimitImporter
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
        ''' Marine limit flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit loads for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit validates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineLimitImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine limit flags for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineLimitOpen(ByVal marineRef As String) As List(Of MarineLimitImporterRow)
            Dim result As New List(Of MarineLimitImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM dbo.MARINE_LIMIT WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineLimitImporterRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine limit re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineLimitByPeriod(ByVal vesselName As String) As List(Of MarineLimitImporterRow)
            Dim result As New List(Of MarineLimitImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM dbo.MARINE_LIMIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineLimitImporterRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.TreatyRef = rdr.GetString(4)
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
