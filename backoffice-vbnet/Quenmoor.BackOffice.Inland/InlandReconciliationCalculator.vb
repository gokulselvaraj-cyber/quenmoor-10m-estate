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

    ''' <summary>Inland reconciliation record as stored by the back office.</summary>
    Public Class InlandReconciliationCalculatorRow
        Public Property ReconciliationNo As String
        Public Property InlandRef As String
        Public Property ReserveAmount As Decimal
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property NetAmount As Decimal
        Public Property LineCount As Integer
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Inland reconciliation reconciles for the claims handler queue.
    ''' </summary>
    Public Class InlandReconciliationCalculator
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
        ''' Inland reconciliation reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReconciliationNo(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReconciliationNo) Then
                problems.Add("Reconciliation no is required")
            ElseIf rec.ReconciliationNo.Length > 12 Then
                problems.Add("Reconciliation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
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
        ''' Inland reconciliation reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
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
        ''' Inland reconciliation re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandReconciliationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland reconciliation reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandReconciliationByPeriod(ByVal grossAmount As Decimal) As List(Of InlandReconciliationCalculatorRow)
            Dim result As New List(Of InlandReconciliationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RECONCILIATION_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, STATUS_CODE FROM dbo.INLAND_RECONCILIATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReconciliationCalculatorRow()
                            rec.ReconciliationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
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
