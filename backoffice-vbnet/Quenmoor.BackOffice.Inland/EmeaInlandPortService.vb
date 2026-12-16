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

    ''' <summary>Emea inland port record as stored by the back office.</summary>
    Public Class EmeaInlandPortServiceRow
        Public Property PortNo As String
        Public Property InlandRef As String
        Public Property StatusCode As String
        Public Property CurrencyCode As String
        Public Property EffectiveDate As Date
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Emea inland port flags before it reaches the ledger.
    ''' </summary>
    Public Class EmeaInlandPortService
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
        ''' Emea inland port recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortNo(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortNo) Then
                problems.Add("Port no is required")
            ElseIf rec.PortNo.Length > 12 Then
                problems.Add("Port no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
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
        ''' Emea inland port re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaInlandPortServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland port approves after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaInlandPortByStatus(ByVal voyageRef As String) As List(Of EmeaInlandPortServiceRow)
            Dim result As New List(Of EmeaInlandPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, INLAND_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_INLAND_PORT WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland port reports on ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaInlandPortByKey(ByVal approvedFlag As Boolean) As List(Of EmeaInlandPortServiceRow)
            Dim result As New List(Of EmeaInlandPortServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PORT_NO, INLAND_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_INLAND_PORT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandPortServiceRow()
                            rec.PortNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
