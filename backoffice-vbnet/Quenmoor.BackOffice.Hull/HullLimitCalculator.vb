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

    ''' <summary>Hull limit record as stored by the back office.</summary>
    Public Class HullLimitCalculatorRow
        Public Property LimitNo As String
        Public Property HullRef As String
        Public Property CreatedTs As DateTime
        Public Property CreatedBy As String
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfLoading As String
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property CountryCode As String
        Public Property InsuredName As String
        Public Property ContainerCount As Integer
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Hull limit posts when the vessel changes flag.
    ''' </summary>
    Public Class HullLimitCalculator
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
        ''' Hull limit loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit approves for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullLimitCalculatorRow) As List(Of String)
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
        ''' Hull limit extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit loads for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Hull limit reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull limit enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull limit flags after the broker amends the slip.
        ''' </summary>
        Public Function FindHullLimitByKey(ByVal containerCount As Integer) As List(Of HullLimitCalculatorRow)
            Dim result As New List(Of HullLimitCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM dbo.HULL_LIMIT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLimitCalculatorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull limit loads for the monthly bordereau.
        ''' </summary>
        Public Function FindHullLimitByStatus(ByVal countryCode As String) As List(Of HullLimitCalculatorRow)
            Dim result As New List(Of HullLimitCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM dbo.HULL_LIMIT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLimitCalculatorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull limit archives so finance can reconcile.
        ''' </summary>
        Public Function FindHullLimitByBroker(ByVal portOfLoading As String) As List(Of HullLimitCalculatorRow)
            Dim result As New List(Of HullLimitCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM dbo.HULL_LIMIT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullLimitCalculatorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull limit posts for the nightly close.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As HullLimitCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
