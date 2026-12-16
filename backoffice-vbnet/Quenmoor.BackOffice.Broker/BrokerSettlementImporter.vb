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

    ''' <summary>Broker settlement record as stored by the back office.</summary>
    Public Class BrokerSettlementImporterRow
        Public Property SettlementNo As String
        Public Property BrokerRef As String
        Public Property PerilCode As String
        Public Property Quantity As Integer
        Public Property ReserveAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property CancelledFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property VoyageRef As String

    End Class

    ''' <summary>
    ''' Broker settlement recalculates for the claims handler queue.
    ''' </summary>
    Public Class BrokerSettlementImporter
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
        ''' Broker settlement recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementNo(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SettlementNo) Then
                problems.Add("Settlement no is required")
            ElseIf rec.SettlementNo.Length > 12 Then
                problems.Add("Settlement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement enriches for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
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
        ''' Broker settlement archives for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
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
        ''' Broker settlement allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement posts for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerSettlementByBroker(ByVal settlementNo As String) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement flags so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker settlement allocates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker settlement re-rates for sanction screening.
        ''' </summary>
        Public Function FindBrokerSettlementByStatus(ByVal lienFlag As Boolean) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerSettlementByBroker2(ByVal cancelledFlag As Boolean) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As BrokerSettlementImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker settlement reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindBrokerSettlementByKey(ByVal effectiveDate As Date) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement posts before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerSettlementByBroker3(ByVal perilCode As String) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement reverses for the nightly close.
        ''' </summary>
        Public Function FindBrokerSettlementByStatus2(ByVal remarks As String) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker settlement reconciles for the nightly close.
        ''' </summary>
        Public Function FindBrokerSettlementByBroker4(ByVal settlementNo As String) As List(Of BrokerSettlementImporterRow)
            Dim result As New List(Of BrokerSettlementImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SETTLEMENT_NO, BROKER_REF, PERIL_CODE, QUANTITY, RESERVE_AMOUNT FROM dbo.BROKER_SETTLEMENT WHERE SETTLEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerSettlementImporterRow()
                            rec.SettlementNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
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
