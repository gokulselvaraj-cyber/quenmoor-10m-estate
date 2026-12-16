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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage insured record as stored by the back office.</summary>
    Public Class StorageInsuredServiceRow
        Public Property InsuredNo As String
        Public Property StorageRef As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property Quantity As Integer
        Public Property CountryCode As String
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Storage insured re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class StorageInsuredService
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
        ''' Storage insured loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured flags for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageInsuredServiceRow) As List(Of String)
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
        ''' Storage insured recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As StorageInsuredServiceRow) As List(Of String)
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
        ''' Storage insured recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage insured posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage insured recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageInsuredByKey(ByVal remarks As String) As List(Of StorageInsuredServiceRow)
            Dim result As New List(Of StorageInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, STORAGE_REF, REMARKS, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_INSURED WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage insured enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredNo2(ByVal rec As StorageInsuredServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage insured reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageInsuredOpen(ByVal insuredNo As String) As List(Of StorageInsuredServiceRow)
            Dim result As New List(Of StorageInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, STORAGE_REF, REMARKS, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_INSURED WHERE INSURED_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage insured approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageInsuredByBroker(ByVal remarks As String) As List(Of StorageInsuredServiceRow)
            Dim result As New List(Of StorageInsuredServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, STORAGE_REF, REMARKS, CONTAINER_COUNT, UPDATED_TS FROM dbo.STORAGE_INSURED WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInsuredServiceRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
