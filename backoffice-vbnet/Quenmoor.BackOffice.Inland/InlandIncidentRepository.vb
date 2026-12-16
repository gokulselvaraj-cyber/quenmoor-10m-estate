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

    ''' <summary>Inland incident record as stored by the back office.</summary>
    Public Class InlandIncidentRepositoryRow
        Public Property IncidentNo As String
        Public Property InlandRef As String
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property PortOfLoading As String
        Public Property StatusCode As String
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property ReserveAmount As Decimal
        Public Property PerilCode As String
        Public Property LineCount As Integer

    End Class

    ''' <summary>
    ''' Inland incident loads for the nightly close.
    ''' </summary>
    Public Class InlandIncidentRepository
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
        ''' Inland incident reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident recalculates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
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
        ''' Inland incident reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident extracts for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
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
        ''' Inland incident approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As InlandIncidentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident approves after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland incident recalculates for the nightly close.
        ''' </summary>
        Public Function FindInlandIncidentByPeriod(ByVal portOfLoading As String) As List(Of InlandIncidentRepositoryRow)
            Dim result As New List(Of InlandIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland incident validates for the nightly close.
        ''' </summary>
        Public Function FindInlandIncidentByKey(ByVal countryCode As String) As List(Of InlandIncidentRepositoryRow)
            Dim result As New List(Of InlandIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland incident extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandIncidentByKey2(ByVal settlementDate As Date) As List(Of InlandIncidentRepositoryRow)
            Dim result As New List(Of InlandIncidentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentRepositoryRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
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
