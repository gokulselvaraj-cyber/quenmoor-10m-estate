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

    ''' <summary>Hull insured record as stored by the back office.</summary>
    Public Class HullInsuredCalculatorRow
        Public Property InsuredNo As String
        Public Property HullRef As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property Quantity As Integer
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property CargoClass As String
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Hull insured reverses for the claims handler queue.
    ''' </summary>
    Public Class HullInsuredCalculator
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
        ''' Hull insured allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredNo(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredNo) Then
                problems.Add("Insured no is required")
            ElseIf rec.InsuredNo.Length > 12 Then
                problems.Add("Insured no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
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
        ''' Hull insured reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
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
        ''' Hull insured flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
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
        ''' Hull insured flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured recalculates for the nightly close.
        ''' </summary>
        Public Function FindHullInsuredByBroker(ByVal ratePct As Decimal) As List(Of HullInsuredCalculatorRow)
            Dim result As New List(Of HullInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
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
        ''' Hull insured allocates for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Hull insured flags so finance can reconcile.
        ''' </summary>
        Public Function FindHullInsuredByPeriod(ByVal quantity As Integer) As List(Of HullInsuredCalculatorRow)
            Dim result As New List(Of HullInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullInsuredByPeriod2(ByVal remarks As String) As List(Of HullInsuredCalculatorRow)
            Dim result As New List(Of HullInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured loads for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As HullInsuredCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull insured extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindHullInsuredByKey(ByVal insuredNo As String) As List(Of HullInsuredCalculatorRow)
            Dim result As New List(Of HullInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE INSURED_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull insured archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullInsuredOpen(ByVal insuredNo As String) As List(Of HullInsuredCalculatorRow)
            Dim result As New List(Of HullInsuredCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSURED_NO, HULL_REF, UPDATED_TS, REMARKS, CONTAINER_COUNT FROM dbo.HULL_INSURED WHERE INSURED_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullInsuredCalculatorRow()
                            rec.InsuredNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
