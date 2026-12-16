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

    ''' <summary>Emea reinsurance claim record as stored by the back office.</summary>
    Public Class EmeaReinsuranceClaimServiceRow
        Public Property ClaimNo As String
        Public Property ReinsuranceRef As String
        Public Property PortOfLoading As String
        Public Property TreatyRef As String
        Public Property CountryCode As String
        Public Property CreatedTs As DateTime
        Public Property VesselName As String
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea reinsurance claim screens so finance can reconcile.
    ''' </summary>
    Public Class EmeaReinsuranceClaimService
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
        ''' Emea reinsurance claim archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateClaimNo(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ClaimNo) Then
                problems.Add("Claim no is required")
            ElseIf rec.ClaimNo.Length > 12 Then
                problems.Add("Claim no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 10 Then
                problems.Add("Reinsurance ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaReinsuranceClaimServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance claim loads so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaReinsuranceClaimByPeriod(ByVal claimNo As String) As List(Of EmeaReinsuranceClaimServiceRow)
            Dim result As New List(Of EmeaReinsuranceClaimServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CLAIM_NO, REINSURANCE_REF, PORT_OF_LOADING, TREATY_REF, COUNTRY_CODE FROM dbo.EMEA_REINSURANCE_CLAIM WHERE CLAIM_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", claimNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceClaimServiceRow()
                            rec.ClaimNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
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
