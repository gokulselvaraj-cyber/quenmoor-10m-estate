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
    Public Class HullReconciliationRepositoryRow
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
    ''' Hull reconciliation enriches when the vessel changes flag.
    ''' </summary>
    Public Class HullReconciliationRepository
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
        ''' Hull reconciliation screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reverses for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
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
        ''' Hull reconciliation recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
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
        ''' Hull reconciliation posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation approves after the broker amends the slip.
        ''' </summary>
        Public Function FindHullReconciliationByKey(ByVal hullRef As String) As List(Of HullReconciliationRepositoryRow)
            Dim result As New List(Of HullReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationRepositoryRow()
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
        ''' Hull reconciliation allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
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
        ''' Hull reconciliation validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Hull reconciliation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation screens so finance can reconcile.
        ''' </summary>
        Public Function FindHullReconciliationByKey2(ByVal reconciliationNo As String) As List(Of HullReconciliationRepositoryRow)
            Dim result As New List(Of HullReconciliationRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE RECONCILIATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reconciliationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationRepositoryRow()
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
        ''' Hull reconciliation enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullReconciliationRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
