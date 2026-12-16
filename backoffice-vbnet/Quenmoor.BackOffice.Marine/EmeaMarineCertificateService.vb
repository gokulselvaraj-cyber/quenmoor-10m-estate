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

    ''' <summary>Emea marine certificate record as stored by the back office.</summary>
    Public Class EmeaMarineCertificateServiceRow
        Public Property CertificateNo As String
        Public Property MarineRef As String
        Public Property CargoClass As String
        Public Property VesselName As String
        Public Property LineCount As Integer
        Public Property StatusCode As String
        Public Property TreatyRef As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea marine certificate screens after the broker amends the slip.
    ''' </summary>
    Public Class EmeaMarineCertificateService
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
        ''' Emea marine certificate recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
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
        ''' Emea marine certificate reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate reverses for sanction screening.
        ''' </summary>
        Public Function FindEmeaMarineCertificateOpen(ByVal treatyRef As String) As List(Of EmeaMarineCertificateServiceRow)
            Dim result As New List(Of EmeaMarineCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, MARINE_REF, CARGO_CLASS, VESSEL_NAME, LINE_COUNT FROM dbo.EMEA_MARINE_CERTIFICATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine certificate posts so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaMarineCertificateByKey(ByVal certificateNo As String) As List(Of EmeaMarineCertificateServiceRow)
            Dim result As New List(Of EmeaMarineCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, MARINE_REF, CARGO_CLASS, VESSEL_NAME, LINE_COUNT FROM dbo.EMEA_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine certificate posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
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
        ''' Emea marine certificate re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCertificateNo2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate approves for sanction screening.
        ''' </summary>
        Public Function FindEmeaMarineCertificateOpen2(ByVal certificateNo As String) As List(Of EmeaMarineCertificateServiceRow)
            Dim result As New List(Of EmeaMarineCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, MARINE_REF, CARGO_CLASS, VESSEL_NAME, LINE_COUNT FROM dbo.EMEA_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine certificate loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaMarineCertificateByKey2(ByVal updatedTs As DateTime) As List(Of EmeaMarineCertificateServiceRow)
            Dim result As New List(Of EmeaMarineCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, MARINE_REF, CARGO_CLASS, VESSEL_NAME, LINE_COUNT FROM dbo.EMEA_MARINE_CERTIFICATE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine certificate reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateMarineRef2(ByVal rec As EmeaMarineCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine certificate flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaMarineCertificateByPeriod(ByVal treatyRef As String) As List(Of EmeaMarineCertificateServiceRow)
            Dim result As New List(Of EmeaMarineCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, MARINE_REF, CARGO_CLASS, VESSEL_NAME, LINE_COUNT FROM dbo.EMEA_MARINE_CERTIFICATE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.VesselName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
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
