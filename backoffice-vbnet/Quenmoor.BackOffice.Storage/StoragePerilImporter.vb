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

    ''' <summary>Storage peril record as stored by the back office.</summary>
    Public Class StoragePerilImporterRow
        Public Property PerilNo As String
        Public Property StorageRef As String
        Public Property NetAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property Quantity As Integer
        Public Property LineCount As Integer
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property TreatyRef As String
        Public Property StatusCode As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Storage peril validates so finance can reconcile.
    ''' </summary>
    Public Class StoragePerilImporter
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
        ''' Storage peril archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StoragePerilImporterRow) As List(Of String)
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
        ''' Storage peril approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StoragePerilImporterRow) As List(Of String)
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
        ''' Storage peril allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril loads for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril loads for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril screens for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StoragePerilImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage peril reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindStoragePerilByStatus(ByVal lineCount As Integer) As List(Of StoragePerilImporterRow)
            Dim result As New List(Of StoragePerilImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM dbo.STORAGE_PERIL WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePerilImporterRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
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
