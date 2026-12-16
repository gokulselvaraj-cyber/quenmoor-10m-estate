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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Emea project exposure record as stored by the back office.</summary>
    Public Class EmeaProjectExposureServiceRow
        Public Property ExposureNo As String
        Public Property ProjectRef As String
        Public Property SumInsured As Decimal
        Public Property RatePct As Decimal
        Public Property CountryCode As String
        Public Property SettlementDate As Date
        Public Property StatusCode As String
        Public Property ContainerCount As Integer
        Public Property LienFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea project exposure allocates for the claims handler queue.
    ''' </summary>
    Public Class EmeaProjectExposureService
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
        ''' Emea project exposure reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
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
        ''' Emea project exposure validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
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
        ''' Emea project exposure posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaProjectExposureByStatus(ByVal lienFlag As Boolean) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exposure re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectExposureByPeriod(ByVal grossAmount As Decimal) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exposure posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaProjectExposureOpen(ByVal projectRef As String) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exposure screens before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaProjectExposureByKey(ByVal lienFlag As Boolean) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exposure flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaProjectExposureServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project exposure approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaProjectExposureByKey2(ByVal settlementDate As Date) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project exposure flags when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea project exposure enriches for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectExposureByPeriod2(ByVal projectRef As String) As List(Of EmeaProjectExposureServiceRow)
            Dim result As New List(Of EmeaProjectExposureServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, PROJECT_REF, SUM_INSURED, RATE_PCT, COUNTRY_CODE FROM dbo.EMEA_PROJECT_EXPOSURE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectExposureServiceRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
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
