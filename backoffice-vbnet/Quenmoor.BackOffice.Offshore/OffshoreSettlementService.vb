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

    ''' <summary>Offshore settlement record as stored by the back office.</summary>
    Public Class OffshoreSettlementServiceRow
        Public Property SettlementNo As String
        Public Property OffshoreRef As String
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property Priority As Integer
        Public Property CreatedBy As String
        Public Property VoyageRef As String
        Public Property UpdatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property SettlementDate As Date
        Public Property CountryCode As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Offshore settlement re-rates ahead of the audit cut-off.
    ''' </summary>
    Public Class OffshoreSettlementService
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
        ''' Offshore settlement loads for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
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
        ''' Offshore settlement re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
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
        ''' Offshore settlement archives for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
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
        ''' Offshore settlement enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement posts for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2005, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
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
        ''' Offshore settlement enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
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
        ''' Offshore settlement screens for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreSettlementOpen(ByVal createdBy As String) As List(Of OffshoreSettlementServiceRow)
            Dim result As New List(Of OffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_SETTLEMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore settlement loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore settlement screens for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore settlement extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement validates for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As OffshoreSettlementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore settlement allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindOffshoreSettlementByBroker(ByVal countryCode As String) As List(Of OffshoreSettlementServiceRow)
            Dim result As New List(Of OffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_SETTLEMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore settlement enriches for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSettlementByKey(ByVal settlementNo As String) As List(Of OffshoreSettlementServiceRow)
            Dim result As New List(Of OffshoreSettlementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, RESERVE_AMOUNT, TAX_AMOUNT FROM dbo.OFFSHORE_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSettlementServiceRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
