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

    ''' <summary>Broker certificate record as stored by the back office.</summary>
    Public Class BrokerCertificateServiceRow
        Public Property CertificateNo As String
        Public Property BrokerRef As String
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property ExpiryDate As Date
        Public Property VoyageRef As String
        Public Property LienFlag As Boolean
        Public Property StatusCode As String
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Broker certificate reconciles after the broker amends the slip.
    ''' </summary>
    Public Class BrokerCertificateService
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
        ''' Broker certificate extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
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
        ''' Broker certificate archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate screens for sanction screening.
        ''' </summary>
        Public Function FindBrokerCertificateByBroker(ByVal createdTs As DateTime) As List(Of BrokerCertificateServiceRow)
            Dim result As New List(Of BrokerCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM dbo.BROKER_CERTIFICATE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker certificate screens for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerCertificateByKey(ByVal contactEmail As String) As List(Of BrokerCertificateServiceRow)
            Dim result As New List(Of BrokerCertificateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM dbo.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCertificateServiceRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker certificate posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker certificate approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As BrokerCertificateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
