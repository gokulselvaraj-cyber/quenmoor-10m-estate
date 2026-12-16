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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit binder record as stored by the back office.</summary>
    Public Class TransitBinderProcessorRow
        Public Property BinderNo As String
        Public Property TransitRef As String
        Public Property Priority As Integer
        Public Property GrossWeightKg As Decimal
        Public Property LineCount As Integer
        Public Property TaxAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property ExpiryDate As Date
        Public Property ContactEmail As String
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Transit binder reverses ahead of the audit cut-off.
    ''' </summary>
    Public Class TransitBinderProcessor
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
        ''' Transit binder posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2006, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode3(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitBinderByStatus(ByVal cargoClass As String) As List(Of TransitBinderProcessorRow)
            Dim result As New List(Of TransitBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.TRANSIT_BINDER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit binder approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef2(ByVal rec As TransitBinderProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit binder validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder validates so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit binder flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount3(ByVal rec As TransitBinderProcessorRow) As List(Of String)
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
        ''' Transit binder extracts for the monthly bordereau.
        ''' </summary>
        Public Function FindTransitBinderByKey(ByVal contactEmail As String) As List(Of TransitBinderProcessorRow)
            Dim result As New List(Of TransitBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.TRANSIT_BINDER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit binder approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitBinderByStatus2(ByVal priority As Integer) As List(Of TransitBinderProcessorRow)
            Dim result As New List(Of TransitBinderProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, TRANSIT_REF, PRIORITY, GROSS_WEIGHT_KG, LINE_COUNT FROM dbo.TRANSIT_BINDER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitBinderProcessorRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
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
