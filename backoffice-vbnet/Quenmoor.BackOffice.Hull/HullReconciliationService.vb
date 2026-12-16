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

    ''' <summary>Hull reconciliation record as stored by the back office.</summary>
    Public Class HullReconciliationServiceRow
        Public Property ReconciliationNo As String
        Public Property HullRef As String
        Public Property ContactEmail As String
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property LienFlag As Boolean
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Hull reconciliation reverses so finance can reconcile.
    ''' </summary>
    Public Class HullReconciliationService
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
        ''' Hull reconciliation screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullReconciliationServiceRow) As List(Of String)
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
        ''' Hull reconciliation approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation flags before it reaches the ledger.
        ''' </summary>
        Public Function FindHullReconciliationByStatus(ByVal lienFlag As Boolean) As List(Of HullReconciliationServiceRow)
            Dim result As New List(Of HullReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull reconciliation flags when the vessel changes flag.
        ''' </summary>
        Public Function FindHullReconciliationByPeriod(ByVal lienFlag As Boolean) As List(Of HullReconciliationServiceRow)
            Dim result As New List(Of HullReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull reconciliation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullReconciliationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindHullReconciliationByStatus2(ByVal reconciliationNo As String) As List(Of HullReconciliationServiceRow)
            Dim result As New List(Of HullReconciliationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationServiceRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.ContactEmail = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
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
