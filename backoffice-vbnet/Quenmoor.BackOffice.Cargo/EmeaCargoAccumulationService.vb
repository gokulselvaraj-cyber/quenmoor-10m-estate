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

    ''' <summary>Emea cargo accumulation record as stored by the back office.</summary>
    Public Class EmeaCargoAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property CargoRef As String
        Public Property LienFlag As Boolean
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property BrokerRef As String
        Public Property CreatedTs As DateTime
        Public Property InsuredName As String
        Public Property RatePct As Decimal
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Emea cargo accumulation reconciles so finance can reconcile.
    ''' </summary>
    Public Class EmeaCargoAccumulationService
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
        ''' Emea cargo accumulation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation screens for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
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
        ''' Emea cargo accumulation reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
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
        ''' Emea cargo accumulation posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaCargoAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo accumulation approves for sanction screening.
        ''' </summary>
        Public Function FindEmeaCargoAccumulationOpen(ByVal vesselName As String) As List(Of EmeaCargoAccumulationServiceRow)
            Dim result As New List(Of EmeaCargoAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, CARGO_REF, LIEN_FLAG, PRIORITY, VESSEL_NAME FROM dbo.EMEA_CARGO_ACCUMULATION WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.VesselName = rdr.GetString(4)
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
