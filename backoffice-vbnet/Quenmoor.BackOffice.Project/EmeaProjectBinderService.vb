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

    ''' <summary>Emea project binder record as stored by the back office.</summary>
    Public Class EmeaProjectBinderServiceRow
        Public Property BinderNo As String
        Public Property ProjectRef As String
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal
        Public Property PerilCode As String
        Public Property GrossWeightKg As Decimal
        Public Property CargoClass As String
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Emea project binder approves for the claims handler queue.
    ''' </summary>
    Public Class EmeaProjectBinderService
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
        ''' Emea project binder recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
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
        ''' Emea project binder posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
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
        ''' Emea project binder enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaProjectBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project binder validates for the nightly close.
        ''' </summary>
        Public Function FindEmeaProjectBinderByKey(ByVal countryCode As String) As List(Of EmeaProjectBinderServiceRow)
            Dim result As New List(Of EmeaProjectBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, COUNTRY_CODE, RATE_PCT, GROSS_AMOUNT FROM dbo.EMEA_PROJECT_BINDER WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project binder enriches for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea project binder posts after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaProjectBinderByStatus(ByVal binderNo As String) As List(Of EmeaProjectBinderServiceRow)
            Dim result As New List(Of EmeaProjectBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, COUNTRY_CODE, RATE_PCT, GROSS_AMOUNT FROM dbo.EMEA_PROJECT_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project binder extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaProjectBinderByKey2(ByVal countryCode As String) As List(Of EmeaProjectBinderServiceRow)
            Dim result As New List(Of EmeaProjectBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, PROJECT_REF, COUNTRY_CODE, RATE_PCT, GROSS_AMOUNT FROM dbo.EMEA_PROJECT_BINDER WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project binder validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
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
