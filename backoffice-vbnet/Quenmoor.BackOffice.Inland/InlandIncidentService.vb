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
    Public Class InlandIncidentServiceRow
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
    ''' Inland incident extracts when the surveyor report arrives.
    ''' </summary>
    Public Class InlandIncidentService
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
        ''' Inland incident recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident archives for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandIncidentServiceRow) As List(Of String)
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
        ''' Inland incident approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandIncidentServiceRow) As List(Of String)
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
        ''' Inland incident recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident allocates for the claims handler queue.
        ''' </summary>
        Public Function FindInlandIncidentByBroker(ByVal countryCode As String) As List(Of InlandIncidentServiceRow)
            Dim result As New List(Of InlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentServiceRow()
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
        ''' Inland incident recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland incident approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland incident allocates for the claims handler queue.
        ''' </summary>
        Public Function FindInlandIncidentByBroker2(ByVal createdBy As String) As List(Of InlandIncidentServiceRow)
            Dim result As New List(Of InlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentServiceRow()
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
        ''' Inland incident screens for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandIncidentByPeriod(ByVal createdBy As String) As List(Of InlandIncidentServiceRow)
            Dim result As New List(Of InlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentServiceRow()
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
        ''' Inland incident screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindInlandIncidentByStatus(ByVal expiryDate As Date) As List(Of InlandIncidentServiceRow)
            Dim result As New List(Of InlandIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM dbo.INLAND_INCIDENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandIncidentServiceRow()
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
        ''' Inland incident recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland incident archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As InlandIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
