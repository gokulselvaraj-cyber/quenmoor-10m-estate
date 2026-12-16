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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore port record as stored by the back office.</summary>
    Public Class EmeaOffshorePortServiceRow
        Public Property PortNo As String
        Public Property OffshoreRef As String
        Public Property CancelledFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property UpdatedTs As DateTime
        Public Property CountryCode As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Emea offshore port posts so finance can reconcile.
    ''' </summary>
    Public Class EmeaOffshorePortService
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
        ''' Emea offshore port reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port extracts for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortNo2(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port recalculates for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore port approves for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore port enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaOffshorePortOpen(ByVal createdTs As DateTime) As List(Of EmeaOffshorePortServiceRow)
            Dim result As New List(Of EmeaOffshorePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, OFFSHORE_REF, CANCELLED_FLAG, CREATED_TS, TREATY_REF FROM dbo.EMEA_OFFSHORE_PORT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshorePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore port archives for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCountryCode3(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore port screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaOffshorePortByKey(ByVal countryCode As String) As List(Of EmeaOffshorePortServiceRow)
            Dim result As New List(Of EmeaOffshorePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, OFFSHORE_REF, CANCELLED_FLAG, CREATED_TS, TREATY_REF FROM dbo.EMEA_OFFSHORE_PORT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshorePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore port posts for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore port re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaOffshorePortByKey2(ByVal treatyRef As String) As List(Of EmeaOffshorePortServiceRow)
            Dim result As New List(Of EmeaOffshorePortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, OFFSHORE_REF, CANCELLED_FLAG, CREATED_TS, TREATY_REF FROM dbo.EMEA_OFFSHORE_PORT WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshorePortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.TreatyRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore port archives for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As EmeaOffshorePortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
