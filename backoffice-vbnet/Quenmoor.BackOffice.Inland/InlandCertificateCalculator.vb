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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland certificate record as stored by the back office.</summary>
    Public Class InlandCertificateCalculatorRow
        Public Property CertificateNo As String
        Public Property InlandRef As String
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property PortOfDischarge As String
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String
        Public Property GrossWeightKg As Decimal
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean
        Public Property CurrencyCode As String
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Inland certificate recalculates when the vessel changes flag.
    ''' </summary>
    Public Class InlandCertificateCalculator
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
        ''' Inland certificate flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate approves so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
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
        ''' Inland certificate reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As InlandCertificateCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland certificate enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandCertificateByStatus(ByVal contactEmail As String) As List(Of InlandCertificateCalculatorRow)
            Dim result As New List(Of InlandCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, INLAND_REF, STATUS_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM dbo.INLAND_CERTIFICATE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland certificate archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandCertificateByKey(ByVal certificateNo As String) As List(Of InlandCertificateCalculatorRow)
            Dim result As New List(Of InlandCertificateCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, INLAND_REF, STATUS_CODE, CONTACT_EMAIL, PORT_OF_DISCHARGE FROM dbo.INLAND_CERTIFICATE WHERE CERTIFICATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", certificateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandCertificateCalculatorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
