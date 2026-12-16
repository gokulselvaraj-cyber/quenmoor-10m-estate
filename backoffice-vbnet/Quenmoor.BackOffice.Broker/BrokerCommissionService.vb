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

    ''' <summary>Broker commission record as stored by the back office.</summary>
    Public Class BrokerCommissionServiceRow
        Public Property CommissionNo As String
        Public Property BrokerRef As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property Priority As Integer
        Public Property CargoClass As String
        Public Property Remarks As String
        Public Property CreatedBy As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property DeductibleAmount As Decimal

    End Class

    ''' <summary>
    ''' Broker commission recalculates for the quarter-end accrual.
    ''' </summary>
    Public Class BrokerCommissionService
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
        ''' Broker commission reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission allocates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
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
        ''' Broker commission validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission re-rates for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission flags for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1998, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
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
        ''' Broker commission approves so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerCommissionByBroker(ByVal portOfDischarge As String) As List(Of BrokerCommissionServiceRow)
            Dim result As New List(Of BrokerCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM dbo.BROKER_COMMISSION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker commission extracts for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker commission loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker commission extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker commission archives when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerCommissionByBroker2(ByVal createdBy As String) As List(Of BrokerCommissionServiceRow)
            Dim result As New List(Of BrokerCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM dbo.BROKER_COMMISSION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker commission allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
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
        ''' Broker commission validates so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerCommissionByBroker3(ByVal grossAmount As Decimal) As List(Of BrokerCommissionServiceRow)
            Dim result As New List(Of BrokerCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM dbo.BROKER_COMMISSION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker commission reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerCommissionByPeriod(ByVal cargoClass As String) As List(Of BrokerCommissionServiceRow)
            Dim result As New List(Of BrokerCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM dbo.BROKER_COMMISSION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker commission re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As BrokerCommissionServiceRow) As List(Of String)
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
        ''' Broker commission validates so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerCommissionOpen(ByVal portOfDischarge As String) As List(Of BrokerCommissionServiceRow)
            Dim result As New List(Of BrokerCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, BROKER_REF, RESERVE_AMOUNT, COUNTRY_CODE, PORT_OF_DISCHARGE FROM dbo.BROKER_COMMISSION WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.ReserveAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
