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

    ''' <summary>Emea inland exclusion record as stored by the back office.</summary>
    Public Class EmeaInlandExclusionServiceRow
        Public Property ExclusionNo As String
        Public Property InlandRef As String
        Public Property ReserveAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property LineCount As Integer
        Public Property LienFlag As Boolean
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Emea inland exclusion screens before it reaches the ledger.
    ''' </summary>
    Public Class EmeaInlandExclusionService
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
        ''' Emea inland exclusion allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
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
        ''' Emea inland exclusion allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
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
        ''' Emea inland exclusion screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland exclusion reverses for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaInlandExclusionByBroker(ByVal inlandRef As String) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland exclusion recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland exclusion enriches for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaInlandExclusionByStatus(ByVal netAmount As Decimal) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland exclusion reports on for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As EmeaInlandExclusionServiceRow) As List(Of String)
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
        ''' Emea inland exclusion allocates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaInlandExclusionByStatus2(ByVal lineCount As Integer) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland exclusion extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaInlandExclusionOpen(ByVal reserveAmount As Decimal) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland exclusion screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandExclusionByKey(ByVal reserveAmount As Decimal) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland exclusion posts for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaInlandExclusionOpen2(ByVal inlandRef As String) As List(Of EmeaInlandExclusionServiceRow)
            Dim result As New List(Of EmeaInlandExclusionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, INLAND_REF, RESERVE_AMOUNT, NET_AMOUNT, LINE_COUNT FROM dbo.EMEA_INLAND_EXCLUSION WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandExclusionServiceRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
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
