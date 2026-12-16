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

    ''' <summary>Emea fleet instalment record as stored by the back office.</summary>
    Public Class EmeaFleetInstalmentServiceRow
        Public Property InstalmentNo As String
        Public Property FleetRef As String
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property Remarks As String
        Public Property EffectiveDate As Date
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea fleet instalment recalculates after the broker amends the slip.
    ''' </summary>
    Public Class EmeaFleetInstalmentService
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
        ''' Emea fleet instalment approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment flags for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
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
        ''' Emea fleet instalment reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment validates for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment archives for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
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
        ''' Emea fleet instalment flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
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
        ''' Emea fleet instalment reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateInstalmentNo2(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet instalment reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As EmeaFleetInstalmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet instalment approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaFleetInstalmentOpen(ByVal remarks As String) As List(Of EmeaFleetInstalmentServiceRow)
            Dim result As New List(Of EmeaFleetInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, RATE_PCT, COUNTRY_CODE, REMARKS FROM dbo.EMEA_FLEET_INSTALMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet instalment reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaFleetInstalmentByBroker(ByVal fleetRef As String) As List(Of EmeaFleetInstalmentServiceRow)
            Dim result As New List(Of EmeaFleetInstalmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, FLEET_REF, RATE_PCT, COUNTRY_CODE, REMARKS FROM dbo.EMEA_FLEET_INSTALMENT WHERE FLEET_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", fleetRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetInstalmentServiceRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet instalment approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
