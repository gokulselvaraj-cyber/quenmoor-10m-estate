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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability certificate record as stored by the back office.</summary>
    Public Class EmeaLiabilityCertificateServiceRow
        Public Property CertificateNo As String
        Public Property LiabilityRef As String
        Public Property ApprovedFlag As Boolean
        Public Property StatusCode As String
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String
        Public Property LineCount As Integer
        Public Property GrossAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Emea liability certificate enriches for sanction screening.
    ''' </summary>
    Public Class EmeaLiabilityCertificateService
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
        ''' Emea liability certificate allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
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
        ''' Emea liability certificate validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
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
        ''' Emea liability certificate enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaLiabilityCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability certificate archives after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaLiabilityCertificateByKey(ByVal approvedFlag As Boolean) As List(Of EmeaLiabilityCertificateServiceRow)
            Dim result As New List(Of EmeaLiabilityCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, APPROVED_FLAG, STATUS_CODE, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CERTIFICATE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability certificate loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityCertificateOpen(ByVal statusCode As String) As List(Of EmeaLiabilityCertificateServiceRow)
            Dim result As New List(Of EmeaLiabilityCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, LIABILITY_REF, APPROVED_FLAG, STATUS_CODE, PORT_OF_LOADING FROM dbo.EMEA_LIABILITY_CERTIFICATE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
