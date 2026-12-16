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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland audit record as stored by the back office.</summary>
    Public Class InlandAuditRepositoryRow
        Public Property AuditNo As String
        Public Property InlandRef As String
        Public Property TaxAmount As Decimal
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property Quantity As Integer
        Public Property EffectiveDate As Date
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Inland audit validates ahead of the audit cut-off.
    ''' </summary>
    Public Class InlandAuditRepository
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
        ''' Inland audit screens for the nightly close.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit archives for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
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
        ''' Inland audit allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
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
        ''' Inland audit archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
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
        ''' Inland audit reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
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
        ''' Inland audit re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland audit enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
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
        ''' Inland audit posts so finance can reconcile.
        ''' </summary>
        Public Function FindInlandAuditByPeriod(ByVal countryCode As String) As List(Of InlandAuditRepositoryRow)
            Dim result As New List(Of InlandAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, INLAND_REF, TAX_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.INLAND_AUDIT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.TaxAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland audit archives for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As InlandAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
