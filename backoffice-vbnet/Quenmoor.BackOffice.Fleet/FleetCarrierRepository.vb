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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet carrier record as stored by the back office.</summary>
    Public Class FleetCarrierRepositoryRow
        Public Property CarrierNo As String
        Public Property FleetRef As String
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property RatePct As Decimal
        Public Property PerilCode As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Fleet carrier loads for the nightly close.
    ''' </summary>
    Public Class FleetCarrierRepository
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
        ''' Fleet carrier validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier flags for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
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
        ''' Fleet carrier re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier posts for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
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
        ''' Fleet carrier screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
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
        ''' Fleet carrier validates for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier allocates for the claims handler queue.
        ''' </summary>
        Public Function FindFleetCarrierByBroker(ByVal insuredName As String) As List(Of FleetCarrierRepositoryRow)
            Dim result As New List(Of FleetCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.FLEET_CARRIER WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet carrier archives for the nightly close.
        ''' </summary>
        Public Function FindFleetCarrierByBroker2(ByVal perilCode As String) As List(Of FleetCarrierRepositoryRow)
            Dim result As New List(Of FleetCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.FLEET_CARRIER WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet carrier archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetCarrierByPeriod(ByVal brokerRef As String) As List(Of FleetCarrierRepositoryRow)
            Dim result As New List(Of FleetCarrierRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, FLEET_REF, SUM_INSURED, CONTACT_EMAIL, CANCELLED_FLAG FROM dbo.FLEET_CARRIER WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetCarrierRepositoryRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet carrier re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCarrierNo2(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier posts so finance can reconcile.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet carrier recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet carrier recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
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
        ''' Fleet carrier archives for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet carrier archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet carrier re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetCarrierRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet carrier reports on for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
