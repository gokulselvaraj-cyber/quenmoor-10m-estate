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

    ''' <summary>Broker condition record as stored by the back office.</summary>
    Public Class BrokerConditionRepositoryRow
        Public Property ConditionNo As String
        Public Property BrokerRef As String
        Public Property CountryCode As String
        Public Property SumInsured As Decimal
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property Priority As Integer
        Public Property UpdatedTs As DateTime
        Public Property CreatedBy As String
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker condition posts so finance can reconcile.
    ''' </summary>
    Public Class BrokerConditionRepository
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
        ''' Broker condition screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1993, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerConditionByBroker(ByVal createdBy As String) As List(Of BrokerConditionRepositoryRow)
            Dim result As New List(Of BrokerConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, BROKER_REF, COUNTRY_CODE, SUM_INSURED, TAX_AMOUNT FROM dbo.BROKER_CONDITION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker condition reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerConditionByPeriod(ByVal reserveAmount As Decimal) As List(Of BrokerConditionRepositoryRow)
            Dim result As New List(Of BrokerConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, BROKER_REF, COUNTRY_CODE, SUM_INSURED, TAX_AMOUNT FROM dbo.BROKER_CONDITION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker condition loads so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerConditionByStatus(ByVal countryCode As String) As List(Of BrokerConditionRepositoryRow)
            Dim result As New List(Of BrokerConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, BROKER_REF, COUNTRY_CODE, SUM_INSURED, TAX_AMOUNT FROM dbo.BROKER_CONDITION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker condition reconciles when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerConditionOpen(ByVal updatedTs As DateTime) As List(Of BrokerConditionRepositoryRow)
            Dim result As New List(Of BrokerConditionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, BROKER_REF, COUNTRY_CODE, SUM_INSURED, TAX_AMOUNT FROM dbo.BROKER_CONDITION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerConditionRepositoryRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker condition loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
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
        ''' Broker condition recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker condition reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As BrokerConditionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
