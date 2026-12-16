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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Emea cargo warranty record as stored by the back office.</summary>
    Public Class EmeaCargoWarrantyServiceRow
        Public Property WarrantyNo As String
        Public Property CargoRef As String
        Public Property Remarks As String
        Public Property ReserveAmount As Decimal
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String
        Public Property CancelledFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Emea cargo warranty flags for the claims handler queue.
    ''' </summary>
    Public Class EmeaCargoWarrantyService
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
        ''' Emea cargo warranty reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty allocates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateWarrantyNo2(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty archives for sanction screening.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo warranty loads for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo warranty allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoWarrantyByPeriod(ByVal cancelledFlag As Boolean) As List(Of EmeaCargoWarrantyServiceRow)
            Dim result As New List(Of EmeaCargoWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, REMARKS, RESERVE_AMOUNT, QUANTITY FROM dbo.EMEA_CARGO_WARRANTY WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.Quantity = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo warranty extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaCargoWarrantyServiceRow) As List(Of String)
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
        ''' Emea cargo warranty flags for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaCargoWarrantyByPeriod2(ByVal brokerRef As String) As List(Of EmeaCargoWarrantyServiceRow)
            Dim result As New List(Of EmeaCargoWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, CARGO_REF, REMARKS, RESERVE_AMOUNT, QUANTITY FROM dbo.EMEA_CARGO_WARRANTY WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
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
