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

    ''' <summary>Inland renewal record as stored by the back office.</summary>
    Public Class InlandRenewalImporterRow
        Public Property RenewalNo As String
        Public Property InlandRef As String
        Public Property DeductibleAmount As Decimal
        Public Property Remarks As String
        Public Property PerilCode As String
        Public Property BrokerRef As String
        Public Property SumInsured As Decimal
        Public Property TaxAmount As Decimal
        Public Property CreatedBy As String
        Public Property GrossWeightKg As Decimal
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Inland renewal screens before it reaches the ledger.
    ''' </summary>
    Public Class InlandRenewalImporter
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
        ''' Inland renewal enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandRenewalImporterRow) As List(Of String)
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
        ''' Inland renewal reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal reverses for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandRenewalImporterRow) As List(Of String)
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
        ''' Inland renewal loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandRenewalImporterRow) As List(Of String)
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
        ''' Inland renewal archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland renewal extracts so finance can reconcile.
        ''' </summary>
        Public Function FindInlandRenewalByKey(ByVal taxAmount As Decimal) As List(Of InlandRenewalImporterRow)
            Dim result As New List(Of InlandRenewalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, REMARKS, PERIL_CODE FROM dbo.INLAND_RENEWAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandRenewalImporterRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland renewal screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As InlandRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
