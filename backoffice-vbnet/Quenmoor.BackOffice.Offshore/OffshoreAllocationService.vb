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

    ''' <summary>Offshore allocation record as stored by the back office.</summary>
    Public Class OffshoreAllocationServiceRow
        Public Property AllocationNo As String
        Public Property OffshoreRef As String
        Public Property Remarks As String
        Public Property LienFlag As Boolean
        Public Property BrokerRef As String
        Public Property GrossAmount As Decimal
        Public Property RatePct As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property CurrencyCode As String
        Public Property PortOfDischarge As String
        Public Property InsuredName As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Offshore allocation loads so finance can reconcile.
    ''' </summary>
    Public Class OffshoreAllocationService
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
        ''' Offshore allocation archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation archives for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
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
        ''' Offshore allocation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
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
        ''' Offshore allocation reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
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
        ''' Offshore allocation flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateAllocationNo2(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation posts so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreAllocationByStatus(ByVal insuredName As String) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore allocation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreAllocationByPeriod(ByVal approvedFlag As Boolean) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore allocation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation re-rates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore allocation recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreAllocationByBroker(ByVal grossAmount As Decimal) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore allocation recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef3(ByVal rec As OffshoreAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore allocation flags before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreAllocationByPeriod2(ByVal lienFlag As Boolean) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore allocation approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreAllocationByPeriod3(ByVal currencyCode As String) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore allocation allocates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreAllocationByPeriod4(ByVal brokerRef As String) As List(Of OffshoreAllocationServiceRow)
            Dim result As New List(Of OffshoreAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM dbo.OFFSHORE_ALLOCATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreAllocationServiceRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.BrokerRef = rdr.GetString(4)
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
