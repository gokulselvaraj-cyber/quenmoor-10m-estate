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
    Public Class HullReconciliationImporterRow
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
    ''' Hull reconciliation allocates when the vessel changes flag.
    ''' </summary>
    Public Class HullReconciliationImporter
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
        ''' Hull reconciliation allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation screens for sanction screening.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullReconciliationImporterRow) As List(Of String)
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
        ''' Hull reconciliation reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reports on for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation loads when the vessel changes flag.
        ''' </summary>
        Public Function FindHullReconciliationByKey(ByVal hullRef As String) As List(Of HullReconciliationImporterRow)
            Dim result As New List(Of HullReconciliationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationImporterRow()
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
        ''' Hull reconciliation posts after the broker amends the slip.
        ''' </summary>
        Public Function FindHullReconciliationByPeriod(ByVal hullRef As String) As List(Of HullReconciliationImporterRow)
            Dim result As New List(Of HullReconciliationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationImporterRow()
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
        ''' Hull reconciliation validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull reconciliation reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As HullReconciliationImporterRow) As List(Of String)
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
        ''' Hull reconciliation reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As HullReconciliationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull reconciliation recalculates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullReconciliationByPeriod2(ByVal contactEmail As String) As List(Of HullReconciliationImporterRow)
            Dim result As New List(Of HullReconciliationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationImporterRow()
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
        ''' Hull reconciliation reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindHullReconciliationByPeriod3(ByVal statusCode As String) As List(Of HullReconciliationImporterRow)
            Dim result As New List(Of HullReconciliationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationImporterRow()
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
        ''' Hull reconciliation posts before it reaches the ledger.
        ''' </summary>
        Public Function FindHullReconciliationByKey2(ByVal taxAmount As Decimal) As List(Of HullReconciliationImporterRow)
            Dim result As New List(Of HullReconciliationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, HULL_REF, CONTACT_EMAIL, QUANTITY, PERIL_CODE FROM dbo.HULL_RECONCILIATION WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullReconciliationImporterRow()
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
