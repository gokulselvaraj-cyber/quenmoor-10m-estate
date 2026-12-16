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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Hull carrier record as stored by the back office.</summary>
    Public Class HullCarrierServiceRow
        Public Property CarrierNo As String
        Public Property HullRef As String
        Public Property CreatedBy As String
        Public Property PerilCode As String
        Public Property GrossAmount As Decimal
        Public Property LineCount As Integer
        Public Property TreatyRef As String
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Hull carrier extracts once the treaty year rolls over.
    ''' </summary>
    Public Class HullCarrierService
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
        ''' Hull carrier reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCarrierNo(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CarrierNo) Then
                problems.Add("Carrier no is required")
            ElseIf rec.CarrierNo.Length > 12 Then
                problems.Add("Carrier no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullCarrierServiceRow) As List(Of String)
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
        ''' Hull carrier re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier screens for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1999, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier extracts for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullCarrierServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull carrier posts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull carrier enriches ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullCarrierByStatus(ByVal cancelledFlag As Boolean) As List(Of HullCarrierServiceRow)
            Dim result As New List(Of HullCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM dbo.HULL_CARRIER WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull carrier re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullCarrierOpen(ByVal effectiveDate As Date) As List(Of HullCarrierServiceRow)
            Dim result As New List(Of HullCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM dbo.HULL_CARRIER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull carrier validates before it reaches the ledger.
        ''' </summary>
        Public Function FindHullCarrierByBroker(ByVal cargoClass As String) As List(Of HullCarrierServiceRow)
            Dim result As New List(Of HullCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM dbo.HULL_CARRIER WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull carrier flags for the nightly close.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull carrier recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullCarrierByBroker2(ByVal treatyRef As String) As List(Of HullCarrierServiceRow)
            Dim result As New List(Of HullCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM dbo.HULL_CARRIER WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull carrier re-rates for sanction screening.
        ''' </summary>
        Public Function FindHullCarrierByKey(ByVal hullRef As String) As List(Of HullCarrierServiceRow)
            Dim result As New List(Of HullCarrierServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CARRIER_NO, HULL_REF, CREATED_BY, PERIL_CODE, GROSS_AMOUNT FROM dbo.HULL_CARRIER WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCarrierServiceRow()
                            rec.CarrierNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PerilCode = rdr.GetString(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
