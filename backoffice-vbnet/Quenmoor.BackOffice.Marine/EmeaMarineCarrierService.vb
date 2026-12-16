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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Emea marine carrier record as stored by the back office.</summary>
    Public Class EmeaMarineCarrierServiceRow
        Public Property CarrierNo As String
        Public Property MarineRef As String
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property CurrencyCode As String
        Public Property VesselName As String
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property PortOfDischarge As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea marine carrier flags after the broker amends the slip.
    ''' </summary>
    Public Class EmeaMarineCarrierService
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
        ''' Emea marine carrier allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier archives for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier reverses for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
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
        ''' Emea marine carrier archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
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
        ''' Emea marine carrier archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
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
        ''' Emea marine carrier reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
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
        ''' Emea marine carrier enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaMarineCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine carrier archives for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaMarineCarrierByPeriod(ByVal marineRef As String) As List(Of EmeaMarineCarrierServiceRow)
            Dim result As New List(Of EmeaMarineCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, MARINE_REF, CONTAINER_COUNT, PRIORITY, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_MARINE_CARRIER WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.ContainerCount = rdr.GetInt32(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
