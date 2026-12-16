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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage accumulation record as stored by the back office.</summary>
    Public Class StorageAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property StorageRef As String
        Public Property InsuredName As String
        Public Property RatePct As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property PerilCode As String
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Storage accumulation enriches for the quarter-end accrual.
    ''' </summary>
    Public Class StorageAccumulationService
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
        ''' Storage accumulation approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 12 Then
                problems.Add("Storage ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation flags for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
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
        ''' Storage accumulation posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation loads for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation screens for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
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
        ''' Storage accumulation loads for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation allocates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage accumulation approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As StorageAccumulationServiceRow) As List(Of String)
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
        ''' Storage accumulation reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageAccumulationByStatus(ByVal ratePct As Decimal) As List(Of StorageAccumulationServiceRow)
            Dim result As New List(Of StorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, INSURED_NAME, RATE_PCT, GROSS_WEIGHT_KG FROM dbo.STORAGE_ACCUMULATION WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.InsuredName = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage accumulation reports on for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
