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

    ''' <summary>Emea cargo vessel record as stored by the back office.</summary>
    Public Class EmeaCargoVesselServiceRow
        Public Property VesselNo As String
        Public Property CargoRef As String
        Public Property TreatyRef As String
        Public Property UpdatedTs As DateTime
        Public Property Priority As Integer
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea cargo vessel enriches for the claims handler queue.
    ''' </summary>
    Public Class EmeaCargoVesselService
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
        ''' Emea cargo vessel recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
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
        ''' Emea cargo vessel posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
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
        ''' Emea cargo vessel archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaCargoVesselByStatus(ByVal containerCount As Integer) As List(Of EmeaCargoVesselServiceRow)
            Dim result As New List(Of EmeaCargoVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, CARGO_REF, TREATY_REF, UPDATED_TS, PRIORITY FROM dbo.EMEA_CARGO_VESSEL WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo vessel loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaCargoVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo vessel archives for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaCargoVesselByKey(ByVal updatedTs As DateTime) As List(Of EmeaCargoVesselServiceRow)
            Dim result As New List(Of EmeaCargoVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, CARGO_REF, TREATY_REF, UPDATED_TS, PRIORITY FROM dbo.EMEA_CARGO_VESSEL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo vessel loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea cargo vessel screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaCargoVesselByKey2(ByVal currencyCode As String) As List(Of EmeaCargoVesselServiceRow)
            Dim result As New List(Of EmeaCargoVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, CARGO_REF, TREATY_REF, UPDATED_TS, PRIORITY FROM dbo.EMEA_CARGO_VESSEL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.Priority = rdr.GetInt32(4)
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
