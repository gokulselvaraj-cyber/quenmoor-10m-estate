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

    ''' <summary>Emea hull limit record as stored by the back office.</summary>
    Public Class EmeaHullLimitServiceRow
        Public Property LimitNo As String
        Public Property HullRef As String
        Public Property CancelledFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property InsuredName As String
        Public Property VoyageRef As String
        Public Property SurveyorRef As String
        Public Property Remarks As String

    End Class

    ''' <summary>
    ''' Emea hull limit flags when the surveyor report arrives.
    ''' </summary>
    Public Class EmeaHullLimitService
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
        ''' Emea hull limit reports on for sanction screening.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullLimitByBroker(ByVal voyageRef As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullLimitByBroker2(ByVal limitNo As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE LIMIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", limitNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaHullLimitOpen(ByVal remarks As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit re-rates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea hull limit approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullLimitByKey(ByVal limitNo As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE LIMIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", limitNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit archives so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaHullLimitByBroker3(ByVal contactEmail As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit posts for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullLimitOpen2(ByVal contactEmail As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull limit validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaHullLimitServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull limit reports on for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaHullLimitByStatus(ByVal voyageRef As String) As List(Of EmeaHullLimitServiceRow)
            Dim result As New List(Of EmeaHullLimitServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CANCELLED_FLAG, RESERVE_AMOUNT, CONTACT_EMAIL FROM dbo.EMEA_HULL_LIMIT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullLimitServiceRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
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
