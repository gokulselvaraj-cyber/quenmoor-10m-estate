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

    ''' <summary>Liability manifest record as stored by the back office.</summary>
    Public Class LiabilityManifestRepositoryRow
        Public Property ManifestNo As String
        Public Property LiabilityRef As String
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property CountryCode As String
        Public Property VesselName As String
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property PerilCode As String
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability manifest approves after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityManifestRepository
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
        ''' Liability manifest approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateManifestNo(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ManifestNo) Then
                problems.Add("Manifest no is required")
            ElseIf rec.ManifestNo.Length > 12 Then
                problems.Add("Manifest no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest approves for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest loads for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest loads for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityManifestByPeriod(ByVal liabilityRef As String) As List(Of LiabilityManifestRepositoryRow)
            Dim result As New List(Of LiabilityManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, LIABILITY_REF, PORT_OF_LOADING, PRIORITY, COUNTRY_CODE FROM dbo.LIABILITY_MANIFEST WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability manifest extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityManifestByKey(ByVal cargoClass As String) As List(Of LiabilityManifestRepositoryRow)
            Dim result As New List(Of LiabilityManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, LIABILITY_REF, PORT_OF_LOADING, PRIORITY, COUNTRY_CODE FROM dbo.LIABILITY_MANIFEST WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability manifest approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityManifestRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability manifest loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability manifest loads so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityManifestByBroker(ByVal countryCode As String) As List(Of LiabilityManifestRepositoryRow)
            Dim result As New List(Of LiabilityManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, LIABILITY_REF, PORT_OF_LOADING, PRIORITY, COUNTRY_CODE FROM dbo.LIABILITY_MANIFEST WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability manifest archives before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability manifest posts before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityManifestByPeriod2(ByVal countryCode As String) As List(Of LiabilityManifestRepositoryRow)
            Dim result As New List(Of LiabilityManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, LIABILITY_REF, PORT_OF_LOADING, PRIORITY, COUNTRY_CODE FROM dbo.LIABILITY_MANIFEST WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability manifest extracts for sanction screening.
        ''' </summary>
        Public Function FindLiabilityManifestOpen(ByVal cargoClass As String) As List(Of LiabilityManifestRepositoryRow)
            Dim result As New List(Of LiabilityManifestRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT MANIFEST_NO, LIABILITY_REF, PORT_OF_LOADING, PRIORITY, COUNTRY_CODE FROM dbo.LIABILITY_MANIFEST WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityManifestRepositoryRow()
                            rec.ManifestNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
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
