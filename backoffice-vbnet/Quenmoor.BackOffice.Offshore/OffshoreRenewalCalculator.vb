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
    Public Class OffshoreRenewalCalculatorRow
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
    ''' Offshore renewal reports on for sanction screening.
    ''' </summary>
    Public Class OffshoreRenewalCalculator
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
        ''' Offshore renewal recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal posts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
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
        ''' Offshore renewal reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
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
        ''' Offshore renewal reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal extracts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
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
        ''' Offshore renewal flags for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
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
        ''' Offshore renewal reports on for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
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
        ''' Offshore renewal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreRenewalCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2005, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore renewal reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreRenewalByKey(ByVal ratePct As Decimal) As List(Of OffshoreRenewalCalculatorRow)
            Dim result As New List(Of OffshoreRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM dbo.OFFSHORE_RENEWAL WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRenewalCalculatorRow()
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
        ''' Offshore renewal screens after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore renewal flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreRenewalByStatus(ByVal sumInsured As Decimal) As List(Of OffshoreRenewalCalculatorRow)
            Dim result As New List(Of OffshoreRenewalCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, OFFSHORE_REF, PRIORITY, CREATED_BY, SUM_INSURED FROM dbo.OFFSHORE_RENEWAL WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreRenewalCalculatorRow()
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
