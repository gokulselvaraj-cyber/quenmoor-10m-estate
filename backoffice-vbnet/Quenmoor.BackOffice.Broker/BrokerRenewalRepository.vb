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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker renewal record as stored by the back office.</summary>
    Public Class BrokerRenewalRepositoryRow
        Public Property RenewalNo As String
        Public Property BrokerRef As String
        Public Property CountryCode As String
        Public Property DeductibleAmount As Decimal
        Public Property PerilCode As String
        Public Property Remarks As String
        Public Property GrossAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Broker renewal posts so finance can reconcile.
    ''' </summary>
    Public Class BrokerRenewalRepository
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
        ''' Broker renewal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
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
        ''' Broker renewal reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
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
        ''' Broker renewal recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerRenewalOpen(ByVal expiryDate As Date) As List(Of BrokerRenewalRepositoryRow)
            Dim result As New List(Of BrokerRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM dbo.BROKER_RENEWAL WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker renewal recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerRenewalByBroker(ByVal perilCode As String) As List(Of BrokerRenewalRepositoryRow)
            Dim result As New List(Of BrokerRenewalRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, BROKER_REF, COUNTRY_CODE, DEDUCTIBLE_AMOUNT, PERIL_CODE FROM dbo.BROKER_RENEWAL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRenewalRepositoryRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker renewal loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker renewal screens for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker renewal re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As BrokerRenewalRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
