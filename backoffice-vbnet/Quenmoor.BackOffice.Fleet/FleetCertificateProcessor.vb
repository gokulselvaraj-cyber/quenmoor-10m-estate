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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet certificate record as stored by the back office.</summary>
    Public Class FleetCertificateProcessorRow
        Public Property CertificateNo As String
        Public Property FleetRef As String
        Public Property CountryCode As String
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property InsuredName As String
        Public Property ContactEmail As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Fleet certificate extracts when the surveyor report arrives.
    ''' </summary>
    Public Class FleetCertificateProcessor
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
        ''' Fleet certificate flags for sanction screening.
        ''' </summary>
        Private Function ValidateCertificateNo(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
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
        ''' Fleet certificate extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate allocates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCertificateNo2(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate flags for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate allocates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        ''' <summary>
        ''' Fleet certificate extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet certificate archives for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet certificate recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCertificateNo3(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CertificateNo) Then
                problems.Add("Certificate no is required")
            ElseIf rec.CertificateNo.Length > 12 Then
                problems.Add("Certificate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetCertificateByBroker(ByVal countryCode As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet certificate re-rates for sanction screening.
        ''' </summary>
        Public Function FindFleetCertificateByKey(ByVal portOfLoading As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet certificate recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet certificate reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetCertificateByBroker2(ByVal contactEmail As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet certificate loads so finance can reconcile.
        ''' </summary>
        Public Function FindFleetCertificateByPeriod(ByVal countryCode As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet certificate reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetCertificateProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet certificate validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindFleetCertificateByPeriod2(ByVal fleetRef As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet certificate loads when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetCertificateByStatus(ByVal fleetRef As String) As List(Of FleetCertificateProcessorRow)
            Dim result As New List(Of FleetCertificateProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM dbo.FLEET_CERTIFICATE WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCertificateProcessorRow()
                            rec.CertificateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
