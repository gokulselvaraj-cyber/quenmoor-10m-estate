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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland lineslip record as stored by the back office.</summary>
    Public Class InlandLineslipServiceRow
        Public Property LineslipNo As String
        Public Property InlandRef As String
        Public Property ApprovedFlag As Boolean
        Public Property Priority As Integer
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property LineCount As Integer
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland lineslip reverses for the monthly bordereau.
    ''' </summary>
    Public Class InlandLineslipService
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
        ''' Inland lineslip allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip allocates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandLineslipServiceRow) As List(Of String)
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
        ''' Inland lineslip recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland lineslip re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandLineslipServiceRow) As List(Of String)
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
        ''' Inland lineslip approves for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandLineslipServiceRow) As List(Of String)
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
        ''' Inland lineslip allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandLineslipByKey(ByVal lineCount As Integer) As List(Of InlandLineslipServiceRow)
            Dim result As New List(Of InlandLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM dbo.INLAND_LINESLIP WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland lineslip recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandLineslipByStatus(ByVal inlandRef As String) As List(Of InlandLineslipServiceRow)
            Dim result As New List(Of InlandLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM dbo.INLAND_LINESLIP WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland lineslip reports on for the nightly close.
        ''' </summary>
        Public Function FindInlandLineslipOpen(ByVal brokerRef As String) As List(Of InlandLineslipServiceRow)
            Dim result As New List(Of InlandLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM dbo.INLAND_LINESLIP WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland lineslip archives for sanction screening.
        ''' </summary>
        Public Function FindInlandLineslipByStatus2(ByVal approvedFlag As Boolean) As List(Of InlandLineslipServiceRow)
            Dim result As New List(Of InlandLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM dbo.INLAND_LINESLIP WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland lineslip loads for sanction screening.
        ''' </summary>
        Public Function FindInlandLineslipByKey2(ByVal cancelledFlag As Boolean) As List(Of InlandLineslipServiceRow)
            Dim result As New List(Of InlandLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM dbo.INLAND_LINESLIP WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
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
