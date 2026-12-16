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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland allocation record as stored by the back office.</summary>
    Public Class InlandAllocationProcessorRow
        Public Property AllocationNo As String
        Public Property InlandRef As String
        Public Property DeductibleAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property GrossWeightKg As Decimal
        Public Property CancelledFlag As Boolean
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Inland allocation approves once the treaty year rolls over.
    ''' </summary>
    Public Class InlandAllocationProcessor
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
        ''' Inland allocation approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation flags for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2002, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation validates so finance can reconcile.
        ''' </summary>
        Public Function FindInlandAllocationByKey(ByVal portOfLoading As String) As List(Of InlandAllocationProcessorRow)
            Dim result As New List(Of InlandAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_ALLOCATION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland allocation validates before it reaches the ledger.
        ''' </summary>
        Public Function FindInlandAllocationOpen(ByVal grossWeightKg As Decimal) As List(Of InlandAllocationProcessorRow)
            Dim result As New List(Of InlandAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland allocation enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland allocation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation posts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 100000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation loads for the claims handler queue.
        ''' </summary>
        Public Function FindInlandAllocationByPeriod(ByVal allocationNo As String) As List(Of InlandAllocationProcessorRow)
            Dim result As New List(Of InlandAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_ALLOCATION WHERE ALLOCATION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", allocationNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland allocation enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount3(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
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
        ''' Inland allocation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateAllocationNo2(ByVal rec As InlandAllocationProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland allocation reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindInlandAllocationByStatus(ByVal netAmount As Decimal) As List(Of InlandAllocationProcessorRow)
            Dim result As New List(Of InlandAllocationProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM dbo.INLAND_ALLOCATION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandAllocationProcessorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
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
