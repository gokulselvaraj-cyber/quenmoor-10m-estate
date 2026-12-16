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

    ''' <summary>Hull commission record as stored by the back office.</summary>
    Public Class HullCommissionCalculatorRow
        Public Property CommissionNo As String
        Public Property HullRef As String
        Public Property LienFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property LineCount As Integer
        Public Property SumInsured As Decimal
        Public Property StatusCode As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property CargoClass As String
        Public Property ReserveAmount As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Hull commission recalculates after the broker amends the slip.
    ''' </summary>
    Public Class HullCommissionCalculator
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
        ''' Hull commission enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullCommissionByStatus(ByVal lienFlag As Boolean) As List(Of HullCommissionCalculatorRow)
            Dim result As New List(Of HullCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, LIEN_FLAG, CONTAINER_COUNT, LINE_COUNT FROM dbo.HULL_COMMISSION WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull commission allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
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
        ''' Hull commission re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullCommissionByBroker(ByVal updatedTs As DateTime) As List(Of HullCommissionCalculatorRow)
            Dim result As New List(Of HullCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, LIEN_FLAG, CONTAINER_COUNT, LINE_COUNT FROM dbo.HULL_COMMISSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull commission archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCommissionNo2(ByVal rec As HullCommissionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull commission recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindHullCommissionByStatus2(ByVal updatedTs As DateTime) As List(Of HullCommissionCalculatorRow)
            Dim result As New List(Of HullCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, LIEN_FLAG, CONTAINER_COUNT, LINE_COUNT FROM dbo.HULL_COMMISSION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull commission archives for the nightly close.
        ''' </summary>
        Public Function FindHullCommissionByBroker2(ByVal commissionNo As String) As List(Of HullCommissionCalculatorRow)
            Dim result As New List(Of HullCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, LIEN_FLAG, CONTAINER_COUNT, LINE_COUNT FROM dbo.HULL_COMMISSION WHERE COMMISSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", commissionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull commission extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull commission allocates for the monthly bordereau.
        ''' </summary>
        Public Function FindHullCommissionByKey(ByVal lineCount As Integer) As List(Of HullCommissionCalculatorRow)
            Dim result As New List(Of HullCommissionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, HULL_REF, LIEN_FLAG, CONTAINER_COUNT, LINE_COUNT FROM dbo.HULL_COMMISSION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullCommissionCalculatorRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.LineCount = rdr.GetInt32(4)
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
