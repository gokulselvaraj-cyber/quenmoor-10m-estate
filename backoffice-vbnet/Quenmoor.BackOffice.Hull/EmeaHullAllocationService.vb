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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Emea hull allocation record as stored by the back office.</summary>
    Public Class EmeaHullAllocationServiceRow
        Public Property AllocationNo As String
        Public Property HullRef As String
        Public Property CreatedBy As String
        Public Property CountryCode As String
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property DeductibleAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property VesselName As String
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Emea hull allocation reverses before it reaches the ledger.
    ''' </summary>
    Public Class EmeaHullAllocationService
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
        ''' Emea hull allocation recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation validates for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaHullAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull allocation extracts for the nightly close.
        ''' </summary>
        Public Function FindEmeaHullAllocationByBroker(ByVal allocationNo As String) As List(Of EmeaHullAllocationServiceRow)
            Dim result As New List(Of EmeaHullAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, HULL_REF, CREATED_BY, COUNTRY_CODE, STATUS_CODE FROM dbo.EMEA_HULL_ALLOCATION WHERE ALLOCATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", allocationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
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
