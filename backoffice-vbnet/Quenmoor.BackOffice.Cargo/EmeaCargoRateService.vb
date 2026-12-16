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

    ''' <summary>Emea cargo rate record as stored by the back office.</summary>
    Public Class EmeaCargoRateServiceRow
        Public Property RateNo As String
        Public Property CargoRef As String
        Public Property GrossAmount As Decimal
        Public Property CargoClass As String
        Public Property ContactEmail As String
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea cargo rate recalculates so finance can reconcile.
    ''' </summary>
    Public Class EmeaCargoRateService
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
        ''' Emea cargo rate recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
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
        ''' Emea cargo rate reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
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
        ''' Emea cargo rate enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoRef2(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo rate enriches for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoRateByBroker(ByVal approvedFlag As Boolean) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoRateByPeriod(ByVal priority As Integer) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo rate loads so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo rate extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaCargoRateServiceRow) As List(Of String)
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
        ''' Emea cargo rate enriches for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo rate reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoRateOpen(ByVal rateNo As String) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE RATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", rateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaCargoRateOpen2(ByVal contactEmail As String) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate reverses for sanction screening.
        ''' </summary>
        Public Function FindEmeaCargoRateByPeriod2(ByVal cargoRef As String) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaCargoRateOpen3(ByVal contactEmail As String) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo rate validates for sanction screening.
        ''' </summary>
        Public Function FindEmeaCargoRateByKey(ByVal createdBy As String) As List(Of EmeaCargoRateServiceRow)
            Dim result As New List(Of EmeaCargoRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, CARGO_REF, GROSS_AMOUNT, CARGO_CLASS, CONTACT_EMAIL FROM dbo.EMEA_CARGO_RATE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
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
