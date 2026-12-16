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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Emea storage currency record as stored by the back office.</summary>
    Public Class EmeaStorageCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property StorageRef As String
        Public Property Remarks As String
        Public Property NetAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property CurrencyCode As String
        Public Property CountryCode As String
        Public Property TreatyRef As String
        Public Property Quantity As Integer
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Emea storage currency posts for the claims handler queue.
    ''' </summary>
    Public Class EmeaStorageCurrencyService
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
        ''' Emea storage currency validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency posts for sanction screening.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency flags for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency flags for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency screens for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage currency screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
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
        ''' Emea storage currency flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage currency reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaStorageCurrencyServiceRow) As List(Of String)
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
        ''' Emea storage currency reports on for sanction screening.
        ''' </summary>
        Public Function FindEmeaStorageCurrencyByPeriod(ByVal countryCode As String) As List(Of EmeaStorageCurrencyServiceRow)
            Dim result As New List(Of EmeaStorageCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, STORAGE_REF, REMARKS, NET_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_CURRENCY WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage currency screens for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaStorageCurrencyOpen(ByVal reserveAmount As Decimal) As List(Of EmeaStorageCurrencyServiceRow)
            Dim result As New List(Of EmeaStorageCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, STORAGE_REF, REMARKS, NET_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_CURRENCY WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
