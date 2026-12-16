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

    ''' <summary>Emea fleet peril record as stored by the back office.</summary>
    Public Class EmeaFleetPerilServiceRow
        Public Property PerilNo As String
        Public Property FleetRef As String
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property PortOfDischarge As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfLoading As String
        Public Property CreatedBy As String
        Public Property Quantity As Integer
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea fleet peril reconciles so finance can reconcile.
    ''' </summary>
    Public Class EmeaFleetPerilService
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
        ''' Emea fleet peril reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2008, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril approves for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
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
        ''' Emea fleet peril re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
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
        ''' Emea fleet peril archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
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
        ''' Emea fleet peril reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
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
        ''' Emea fleet peril loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaFleetPerilOpen(ByVal perilNo As String) As List(Of EmeaFleetPerilServiceRow)
            Dim result As New List(Of EmeaFleetPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, FLEET_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, GROSS_AMOUNT FROM dbo.EMEA_FLEET_PERIL WHERE PERIL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet peril recalculates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet peril reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As EmeaFleetPerilServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea fleet peril loads after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaFleetPerilByBroker(ByVal cancelledFlag As Boolean) As List(Of EmeaFleetPerilServiceRow)
            Dim result As New List(Of EmeaFleetPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, FLEET_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, GROSS_AMOUNT FROM dbo.EMEA_FLEET_PERIL WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet peril validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet peril extracts for the nightly close.
        ''' </summary>
        Public Function FindEmeaFleetPerilByBroker2(ByVal portOfLoading As String) As List(Of EmeaFleetPerilServiceRow)
            Dim result As New List(Of EmeaFleetPerilServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, FLEET_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, GROSS_AMOUNT FROM dbo.EMEA_FLEET_PERIL WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaFleetPerilServiceRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea fleet peril flags once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea fleet peril validates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
