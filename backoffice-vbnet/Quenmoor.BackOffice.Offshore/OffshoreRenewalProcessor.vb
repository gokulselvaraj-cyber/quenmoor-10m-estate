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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore renewal record as stored by the back office.</summary>
    Public Class OffshoreRenewalProcessorRow
        Public Property RenewalNo As String
        Public Property OffshoreRef As String
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property TaxAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property GrossAmount As Decimal
        Public Property LineCount As Integer
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Offshore renewal re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class OffshoreRenewalProcessor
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
        ''' Offshore renewal reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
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
        ''' Offshore renewal screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreRenewalProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal extracts for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreRenewalByPeriod(ByVal netAmount As Decimal) As List(Of OffshoreRenewalProcessorRow)
            Dim result As New List(Of OffshoreRenewalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM dbo.OFFSHORE_RENEWAL WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRenewalProcessorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore renewal posts for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreRenewalByStatus(ByVal taxAmount As Decimal) As List(Of OffshoreRenewalProcessorRow)
            Dim result As New List(Of OffshoreRenewalProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM dbo.OFFSHORE_RENEWAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRenewalProcessorRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
