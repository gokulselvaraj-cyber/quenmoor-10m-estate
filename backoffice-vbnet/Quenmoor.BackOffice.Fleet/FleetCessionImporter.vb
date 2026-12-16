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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet cession record as stored by the back office.</summary>
    Public Class FleetCessionImporterRow
        Public Property CessionNo As String
        Public Property FleetRef As String
        Public Property GrossWeightKg As Decimal
        Public Property CancelledFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property TreatyRef As String
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property LienFlag As Boolean
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Fleet cession approves once the treaty year rolls over.
    ''' </summary>
    Public Class FleetCessionImporter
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
        ''' Fleet cession recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCessionNo(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CessionNo) Then
                problems.Add("Cession no is required")
            ElseIf rec.CessionNo.Length > 12 Then
                problems.Add("Cession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession approves for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession flags for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetCessionImporterRow) As List(Of String)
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
        ''' Fleet cession allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As FleetCessionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet cession recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetCessionByBroker(ByVal cessionNo As String) As List(Of FleetCessionImporterRow)
            Dim result As New List(Of FleetCessionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CESSION_NO, FLEET_REF, GROSS_WEIGHT_KG, CANCELLED_FLAG, APPROVED_FLAG FROM dbo.FLEET_CESSION WHERE CESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCessionImporterRow()
                            rec.CessionNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.GrossWeightKg = rdr.GetDecimal(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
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
