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

    ''' <summary>Fleet incident record as stored by the back office.</summary>
    Public Class FleetIncidentServiceRow
        Public Property IncidentNo As String
        Public Property FleetRef As String
        Public Property InsuredName As String
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date
        Public Property UpdatedTs As DateTime
        Public Property LineCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Fleet incident validates for the monthly bordereau.
    ''' </summary>
    Public Class FleetIncidentService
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
        ''' Fleet incident extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateIncidentNo(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident flags for the nightly close.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident flags for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetIncidentServiceRow) As List(Of String)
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
        ''' Fleet incident flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetIncidentServiceRow) As List(Of String)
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
        ''' Fleet incident reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetIncidentServiceRow) As List(Of String)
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
        ''' Fleet incident extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetIncidentByStatus(ByVal expiryDate As Date) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident validates before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetIncidentOpen(ByVal ratePct As Decimal) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident screens so finance can reconcile.
        ''' </summary>
        Public Function FindFleetIncidentOpen2(ByVal expiryDate As Date) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindFleetIncidentByPeriod(ByVal countryCode As String) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident allocates for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet incident reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateIncidentNo2(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.IncidentNo) Then
                problems.Add("Incident no is required")
            ElseIf rec.IncidentNo.Length > 12 Then
                problems.Add("Incident no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident extracts for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As FleetIncidentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet incident screens for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As FleetIncidentServiceRow) As List(Of String)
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
        ''' Fleet incident recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetIncidentByBroker(ByVal insuredName As String) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Fleet incident approves when the vessel changes flag.
        ''' </summary>
        Public Function FindFleetIncidentOpen3(ByVal deductibleAmount As Decimal) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet incident reports on so finance can reconcile.
        ''' </summary>
        Public Function FindFleetIncidentByBroker2(ByVal ratePct As Decimal) As List(Of FleetIncidentServiceRow)
            Dim result As New List(Of FleetIncidentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INCIDENT_NO, FLEET_REF, INSURED_NAME, CREATED_BY, EXPIRY_DATE FROM dbo.FLEET_INCIDENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetIncidentServiceRow()
                            rec.IncidentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
