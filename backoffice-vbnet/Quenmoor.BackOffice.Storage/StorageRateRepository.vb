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

    ''' <summary>Storage rate record as stored by the back office.</summary>
    Public Class StorageRateRepositoryRow
        Public Property RateNo As String
        Public Property StorageRef As String
        Public Property Quantity As Integer
        Public Property StatusCode As String
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property ContactEmail As String
        Public Property Priority As Integer
        Public Property PortOfDischarge As String
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Storage rate approves for the quarter-end accrual.
    ''' </summary>
    Public Class StorageRateRepository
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
        ''' Storage rate screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageRateRepositoryRow) As List(Of String)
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
        ''' Storage rate enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageRateRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage rate loads when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageRateOpen(ByVal quantity As Integer) As List(Of StorageRateRepositoryRow)
            Dim result As New List(Of StorageRateRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM dbo.STORAGE_RATE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageRateRepositoryRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Quantity = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
