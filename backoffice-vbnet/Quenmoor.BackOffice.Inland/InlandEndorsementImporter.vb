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

    ''' <summary>Inland endorsement record as stored by the back office.</summary>
    Public Class InlandEndorsementImporterRow
        Public Property EndorsementNo As String
        Public Property InlandRef As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property ContainerCount As Integer
        Public Property RatePct As Decimal
        Public Property VesselName As String
        Public Property Priority As Integer
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Inland endorsement flags before it reaches the ledger.
    ''' </summary>
    Public Class InlandEndorsementImporter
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
        ''' Inland endorsement recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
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
        ''' Inland endorsement extracts for the nightly close.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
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
        ''' Inland endorsement posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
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
        ''' Inland endorsement flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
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
        ''' Inland endorsement re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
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
        ''' Inland endorsement re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindInlandEndorsementOpen(ByVal inlandRef As String) As List(Of InlandEndorsementImporterRow)
            Dim result As New List(Of InlandEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM dbo.INLAND_ENDORSEMENT WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland endorsement re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement flags before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandEndorsementByKey(ByVal reserveAmount As Decimal) As List(Of InlandEndorsementImporterRow)
            Dim result As New List(Of InlandEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM dbo.INLAND_ENDORSEMENT WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland endorsement loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount3(ByVal rec As InlandEndorsementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland endorsement flags after the broker amends the slip.
        ''' </summary>
        Public Function FindInlandEndorsementByStatus(ByVal expiryDate As Date) As List(Of InlandEndorsementImporterRow)
            Dim result As New List(Of InlandEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM dbo.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland endorsement enriches for sanction screening.
        ''' </summary>
        Public Function FindInlandEndorsementByStatus2(ByVal endorsementNo As String) As List(Of InlandEndorsementImporterRow)
            Dim result As New List(Of InlandEndorsementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM dbo.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", endorsementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandEndorsementImporterRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.LienFlag = rdr.GetBoolean(4)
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
