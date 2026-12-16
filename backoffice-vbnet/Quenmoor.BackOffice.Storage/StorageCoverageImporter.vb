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

    ''' <summary>Storage coverage record as stored by the back office.</summary>
    Public Class StorageCoverageImporterRow
        Public Property CoverageNo As String
        Public Property StorageRef As String
        Public Property TreatyRef As String
        Public Property VoyageRef As String
        Public Property PerilCode As String
        Public Property Quantity As Integer
        Public Property LienFlag As Boolean
        Public Property ContactEmail As String
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Storage coverage enriches once the treaty year rolls over.
    ''' </summary>
    Public Class StorageCoverageImporter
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
        ''' Storage coverage re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCoverageNo(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CoverageNo) Then
                problems.Add("Coverage no is required")
            ElseIf rec.CoverageNo.Length > 12 Then
                problems.Add("Coverage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageCoverageImporterRow) As List(Of String)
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
        ''' Storage coverage archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage archives for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageCoverageImporterRow) As List(Of String)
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
        ''' Storage coverage extracts for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageCoverageOpen(ByVal coverageNo As String) As List(Of StorageCoverageImporterRow)
            Dim result As New List(Of StorageCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, STORAGE_REF, TREATY_REF, VOYAGE_REF, PERIL_CODE FROM dbo.STORAGE_COVERAGE WHERE COVERAGE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", coverageNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage coverage re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindStorageCoverageOpen2(ByVal quantity As Integer) As List(Of StorageCoverageImporterRow)
            Dim result As New List(Of StorageCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, STORAGE_REF, TREATY_REF, VOYAGE_REF, PERIL_CODE FROM dbo.STORAGE_COVERAGE WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage coverage archives so finance can reconcile.
        ''' </summary>
        Public Function FindStorageCoverageByPeriod(ByVal netAmount As Decimal) As List(Of StorageCoverageImporterRow)
            Dim result As New List(Of StorageCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, STORAGE_REF, TREATY_REF, VOYAGE_REF, PERIL_CODE FROM dbo.STORAGE_COVERAGE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage coverage extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As StorageCoverageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage coverage posts so finance can reconcile.
        ''' </summary>
        Public Function FindStorageCoverageByPeriod2(ByVal perilCode As String) As List(Of StorageCoverageImporterRow)
            Dim result As New List(Of StorageCoverageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COVERAGE_NO, STORAGE_REF, TREATY_REF, VOYAGE_REF, PERIL_CODE FROM dbo.STORAGE_COVERAGE WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCoverageImporterRow()
                            rec.CoverageNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.TreatyRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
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
