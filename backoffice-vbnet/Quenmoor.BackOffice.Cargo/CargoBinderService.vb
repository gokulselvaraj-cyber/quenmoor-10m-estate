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

    ''' <summary>Cargo binder record as stored by the back office.</summary>
    Public Class CargoBinderServiceRow
        Public Property BinderNo As String
        Public Property CargoRef As String
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property Remarks As String
        Public Property LineCount As Integer
        Public Property EffectiveDate As Date
        Public Property PortOfDischarge As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Cargo binder reconciles after the broker amends the slip.
    ''' </summary>
    Public Class CargoBinderService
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
        ''' Cargo binder screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As CargoBinderServiceRow) As List(Of String)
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
        ''' Cargo binder reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder validates for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder loads for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder reports on for sanction screening.
        ''' </summary>
        Private Function ValidateBinderNo2(ByVal rec As CargoBinderServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo binder re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo binder reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindCargoBinderOpen(ByVal portOfDischarge As String) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo binder flags for the claims handler queue.
        ''' </summary>
        Public Function FindCargoBinderByStatus(ByVal effectiveDate As Date) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo binder extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo binder extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoBinderByPeriod(ByVal effectiveDate As Date) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo binder re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As CargoBinderServiceRow) As List(Of String)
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
        ''' Cargo binder enriches for the nightly close.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo binder screens before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoBinderByKey(ByVal lineCount As Integer) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo binder reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoBinderByPeriod2(ByVal binderNo As String) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo binder enriches for the nightly close.
        ''' </summary>
        Public Function FindCargoBinderByBroker(ByVal binderNo As String) As List(Of CargoBinderServiceRow)
            Dim result As New List(Of CargoBinderServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, CARGO_REF, CONTAINER_COUNT, STATUS_CODE, CONTACT_EMAIL FROM dbo.CARGO_BINDER WHERE BINDER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", binderNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBinderServiceRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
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
