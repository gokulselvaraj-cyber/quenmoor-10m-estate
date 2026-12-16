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

    ''' <summary>Fleet excess record as stored by the back office.</summary>
    Public Class FleetExcessRepositoryRow
        Public Property ExcessNo As String
        Public Property FleetRef As String
        Public Property BrokerRef As String
        Public Property ApprovedFlag As Boolean
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property CancelledFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Fleet excess flags when the surveyor report arrives.
    ''' </summary>
    Public Class FleetExcessRepository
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
        ''' Fleet excess re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess validates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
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
        ''' Fleet excess validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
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
        ''' Fleet excess archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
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
        ''' Fleet excess reports on for the claims handler queue.
        ''' </summary>
        Public Function FindFleetExcessOpen(ByVal contactEmail As String) As List(Of FleetExcessRepositoryRow)
            Dim result As New List(Of FleetExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM dbo.FLEET_EXCESS WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExcessRepositoryRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet excess archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet excess screens for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet excess loads after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetExcessByKey(ByVal contactEmail As String) As List(Of FleetExcessRepositoryRow)
            Dim result As New List(Of FleetExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM dbo.FLEET_EXCESS WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExcessRepositoryRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet excess flags so finance can reconcile.
        ''' </summary>
        Public Function FindFleetExcessOpen2(ByVal approvedFlag As Boolean) As List(Of FleetExcessRepositoryRow)
            Dim result As New List(Of FleetExcessRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM dbo.FLEET_EXCESS WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetExcessRepositoryRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet excess posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef3(ByVal rec As FleetExcessRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
