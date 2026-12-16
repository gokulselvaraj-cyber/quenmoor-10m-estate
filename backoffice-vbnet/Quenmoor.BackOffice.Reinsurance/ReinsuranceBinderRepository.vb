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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance binder record as stored by the back office.</summary>
    Public Class ReinsuranceBinderRepositoryRow
        Public Property BinderNo As String
        Public Property ReinsuranceRef As String
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property Quantity As Integer
        Public Property NetAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property TaxAmount As Decimal
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Reinsurance binder validates so finance can reconcile.
    ''' </summary>
    Public Class ReinsuranceBinderRepository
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
        ''' Reinsurance binder reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance binder extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance binder enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance binder extracts for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder extracts for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance binder loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As ReinsuranceBinderRepositoryRow) As List(Of String)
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
        ''' Reinsurance binder extracts once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Reinsurance binder posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceBinderByStatus(ByVal reinsuranceRef As String) As List(Of ReinsuranceBinderRepositoryRow)
            Dim result As New List(Of ReinsuranceBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM dbo.REINSURANCE_BINDER WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance binder reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindReinsuranceBinderByPeriod(ByVal grossWeightKg As Decimal) As List(Of ReinsuranceBinderRepositoryRow)
            Dim result As New List(Of ReinsuranceBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM dbo.REINSURANCE_BINDER WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance binder archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindReinsuranceBinderByKey(ByVal brokerRef As String) As List(Of ReinsuranceBinderRepositoryRow)
            Dim result As New List(Of ReinsuranceBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, REINSURANCE_REF, GROSS_AMOUNT, BROKER_REF, QUANTITY FROM dbo.REINSURANCE_BINDER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.BrokerRef = rdr.GetString(3)
                            rec.Quantity = rdr.GetInt32(4)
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
