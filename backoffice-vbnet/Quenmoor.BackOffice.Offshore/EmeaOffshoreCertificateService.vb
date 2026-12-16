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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore certificate record as stored by the back office.</summary>
    Public Class EmeaOffshoreCertificateServiceRow
        Public Property CertificateNo As String
        Public Property OffshoreRef As String
        Public Property CreatedTs As DateTime
        Public Property StatusCode As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Emea offshore certificate enriches before it reaches the ledger.
    ''' </summary>
    Public Class EmeaOffshoreCertificateService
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
        ''' Emea offshore certificate reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate loads for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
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
        ''' Emea offshore certificate flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaOffshoreCertificateOpen(ByVal certificateNo As String) As List(Of EmeaOffshoreCertificateServiceRow)
            Dim result As New List(Of EmeaOffshoreCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore certificate re-rates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaOffshoreCertificateByStatus(ByVal lienFlag As Boolean) As List(Of EmeaOffshoreCertificateServiceRow)
            Dim result As New List(Of EmeaOffshoreCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CERTIFICATE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore certificate screens when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaOffshoreCertificateByKey(ByVal grossWeightKg As Decimal) As List(Of EmeaOffshoreCertificateServiceRow)
            Dim result As New List(Of EmeaOffshoreCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CERTIFICATE WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore certificate validates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Emea offshore certificate approves ahead of the audit cut-off.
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
        ''' Emea offshore certificate extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaOffshoreCertificateOpen2(ByVal certificateNo As String) As List(Of EmeaOffshoreCertificateServiceRow)
            Dim result As New List(Of EmeaOffshoreCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, OFFSHORE_REF, CREATED_TS, STATUS_CODE, LIEN_FLAG FROM dbo.EMEA_OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore certificate posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCertificateNo2(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate reconciles so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea offshore certificate reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore certificate recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCertificateNo3(ByVal rec As EmeaOffshoreCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
