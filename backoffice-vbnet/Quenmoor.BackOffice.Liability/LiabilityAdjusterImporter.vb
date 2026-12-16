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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability adjuster record as stored by the back office.</summary>
    Public Class LiabilityAdjusterImporterRow
        Public Property AdjusterNo As String
        Public Property LiabilityRef As String
        Public Property VoyageRef As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property CreatedBy As String
        Public Property PerilCode As String
        Public Property Remarks As String
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Liability adjuster re-rates once the treaty year rolls over.
    ''' </summary>
    Public Class LiabilityAdjusterImporter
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
        ''' Liability adjuster reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateAdjusterNo(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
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
        ''' Liability adjuster loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster extracts for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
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
        ''' Liability adjuster allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindLiabilityAdjusterByStatus(ByVal liabilityRef As String) As List(Of LiabilityAdjusterImporterRow)
            Dim result As New List(Of LiabilityAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, LIABILITY_REF, VOYAGE_REF, LIEN_FLAG, LINE_COUNT FROM dbo.LIABILITY_ADJUSTER WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability adjuster approves for the nightly close.
        ''' </summary>
        Public Function FindLiabilityAdjusterByKey(ByVal adjusterNo As String) As List(Of LiabilityAdjusterImporterRow)
            Dim result As New List(Of LiabilityAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, LIABILITY_REF, VOYAGE_REF, LIEN_FLAG, LINE_COUNT FROM dbo.LIABILITY_ADJUSTER WHERE ADJUSTER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", adjusterNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability adjuster archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityAdjusterByStatus2(ByVal voyageRef As String) As List(Of LiabilityAdjusterImporterRow)
            Dim result As New List(Of LiabilityAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, LIABILITY_REF, VOYAGE_REF, LIEN_FLAG, LINE_COUNT FROM dbo.LIABILITY_ADJUSTER WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability adjuster posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability adjuster posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster re-rates for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability adjuster allocates for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityAdjusterByPeriod(ByVal lienFlag As Boolean) As List(Of LiabilityAdjusterImporterRow)
            Dim result As New List(Of LiabilityAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, LIABILITY_REF, VOYAGE_REF, LIEN_FLAG, LINE_COUNT FROM dbo.LIABILITY_ADJUSTER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability adjuster screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateAdjusterNo2(ByVal rec As LiabilityAdjusterImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AdjusterNo) Then
                problems.Add("Adjuster no is required")
            ElseIf rec.AdjusterNo.Length > 12 Then
                problems.Add("Adjuster no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability adjuster reverses so finance can reconcile.
        ''' </summary>
        Public Function FindLiabilityAdjusterByStatus3(ByVal liabilityRef As String) As List(Of LiabilityAdjusterImporterRow)
            Dim result As New List(Of LiabilityAdjusterImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ADJUSTER_NO, LIABILITY_REF, VOYAGE_REF, LIEN_FLAG, LINE_COUNT FROM dbo.LIABILITY_ADJUSTER WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAdjusterImporterRow()
                            rec.AdjusterNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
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
