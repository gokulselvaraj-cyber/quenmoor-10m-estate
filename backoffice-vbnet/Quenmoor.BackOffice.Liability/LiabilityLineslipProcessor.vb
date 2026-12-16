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

    ''' <summary>Liability lineslip record as stored by the back office.</summary>
    Public Class LiabilityLineslipProcessorRow
        Public Property LineslipNo As String
        Public Property LiabilityRef As String
        Public Property InsuredName As String
        Public Property StatusCode As String
        Public Property CountryCode As String
        Public Property PerilCode As String
        Public Property RatePct As Decimal
        Public Property CargoClass As String
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Liability lineslip allocates for the quarter-end accrual.
    ''' </summary>
    Public Class LiabilityLineslipProcessor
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
        ''' Liability lineslip screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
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
        ''' Liability lineslip approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityLineslipProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability lineslip archives when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityLineslipByKey(ByVal liabilityRef As String) As List(Of LiabilityLineslipProcessorRow)
            Dim result As New List(Of LiabilityLineslipProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM dbo.LIABILITY_LINESLIP WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityLineslipProcessorRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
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
