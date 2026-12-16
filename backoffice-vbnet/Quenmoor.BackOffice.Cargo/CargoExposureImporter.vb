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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo exposure record as stored by the back office.</summary>
    Public Class CargoExposureImporterRow
        Public Property ExposureNo As String
        Public Property CargoRef As String
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property SettlementDate As Date
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property Remarks As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Cargo exposure reverses once the treaty year rolls over.
    ''' </summary>
    Public Class CargoExposureImporter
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
        ''' Cargo exposure enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExposureNo(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExposureNo) Then
                problems.Add("Exposure no is required")
            ElseIf rec.ExposureNo.Length > 12 Then
                problems.Add("Exposure no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure screens for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure reverses for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure validates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As CargoExposureImporterRow) As List(Of String)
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
        ''' Cargo exposure allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As CargoExposureImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo exposure allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoExposureByPeriod(ByVal perilCode As String) As List(Of CargoExposureImporterRow)
            Dim result As New List(Of CargoExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM dbo.CARGO_EXPOSURE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exposure reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindCargoExposureOpen(ByVal remarks As String) As List(Of CargoExposureImporterRow)
            Dim result As New List(Of CargoExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM dbo.CARGO_EXPOSURE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo exposure archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo exposure re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoExposureByKey(ByVal expiryDate As Date) As List(Of CargoExposureImporterRow)
            Dim result As New List(Of CargoExposureImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXPOSURE_NO, CARGO_REF, CONTACT_EMAIL, PERIL_CODE, SETTLEMENT_DATE FROM dbo.CARGO_EXPOSURE WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoExposureImporterRow()
                            rec.ExposureNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
