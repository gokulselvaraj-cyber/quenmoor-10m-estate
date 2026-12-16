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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Emea hull premium record as stored by the back office.</summary>
    Public Class EmeaHullPremiumServiceRow
        Public Property PremiumNo As String
        Public Property HullRef As String
        Public Property PortOfDischarge As String
        Public Property ExpiryDate As Date
        Public Property Quantity As Integer
        Public Property CargoClass As String
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property LineCount As Integer
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea hull premium re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaHullPremiumService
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
        ''' Emea hull premium approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium flags for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium reverses for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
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
        ''' Emea hull premium reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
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
        ''' Emea hull premium allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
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
        ''' Emea hull premium approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaHullPremiumByPeriod(ByVal portOfLoading As String) As List(Of EmeaHullPremiumServiceRow)
            Dim result As New List(Of EmeaHullPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, PORT_OF_DISCHARGE, EXPIRY_DATE, QUANTITY FROM dbo.EMEA_HULL_PREMIUM WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull premium approves before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullPremiumOpen(ByVal quantity As Integer) As List(Of EmeaHullPremiumServiceRow)
            Dim result As New List(Of EmeaHullPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, PORT_OF_DISCHARGE, EXPIRY_DATE, QUANTITY FROM dbo.EMEA_HULL_PREMIUM WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull premium loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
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
        ''' Emea hull premium allocates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaHullPremiumByStatus(ByVal portOfDischarge As String) As List(Of EmeaHullPremiumServiceRow)
            Dim result As New List(Of EmeaHullPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, PORT_OF_DISCHARGE, EXPIRY_DATE, QUANTITY FROM dbo.EMEA_HULL_PREMIUM WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull premium allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium flags for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaHullPremiumByKey(ByVal expiryDate As Date) As List(Of EmeaHullPremiumServiceRow)
            Dim result As New List(Of EmeaHullPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, PORT_OF_DISCHARGE, EXPIRY_DATE, QUANTITY FROM dbo.EMEA_HULL_PREMIUM WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull premium enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull premium posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull premium validates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullPremiumByStatus2(ByVal premiumNo As String) As List(Of EmeaHullPremiumServiceRow)
            Dim result As New List(Of EmeaHullPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, HULL_REF, PORT_OF_DISCHARGE, EXPIRY_DATE, QUANTITY FROM dbo.EMEA_HULL_PREMIUM WHERE PREMIUM_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", premiumNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ExpiryDate = rdr.GetDateTime(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull premium reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag3(ByVal rec As EmeaHullPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
