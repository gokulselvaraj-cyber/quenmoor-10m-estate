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

    ''' <summary>Hull slip record as stored by the back office.</summary>
    Public Class HullSlipImporterRow
        Public Property SlipNo As String
        Public Property HullRef As String
        Public Property PerilCode As String
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property GrossAmount As Decimal
        Public Property Quantity As Integer
        Public Property RatePct As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property CancelledFlag As Boolean
        Public Property TreatyRef As String
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Hull slip reverses ahead of the audit cut-off.
    ''' </summary>
    Public Class HullSlipImporter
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
        ''' Hull slip allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 12 Then
                problems.Add("Hull ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As HullSlipImporterRow) As List(Of String)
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
        ''' Hull slip reports on for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As HullSlipImporterRow) As List(Of String)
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
        ''' Hull slip approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As HullSlipImporterRow) As List(Of String)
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
        ''' Hull slip archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As HullSlipImporterRow) As List(Of String)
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
        ''' Hull slip validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindHullSlipByBroker(ByVal approvedFlag As Boolean) As List(Of HullSlipImporterRow)
            Dim result As New List(Of HullSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM dbo.HULL_SLIP WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull slip allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindHullSlipByStatus(ByVal grossWeightKg As Decimal) As List(Of HullSlipImporterRow)
            Dim result As New List(Of HullSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM dbo.HULL_SLIP WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull slip allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull slip reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As HullSlipImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Hull slip reconciles for the quarter-end accrual.
        ''' </summary>
        Public Function FindHullSlipByKey(ByVal perilCode As String) As List(Of HullSlipImporterRow)
            Dim result As New List(Of HullSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM dbo.HULL_SLIP WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull slip posts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Hull slip recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindHullSlipByPeriod(ByVal treatyRef As String) As List(Of HullSlipImporterRow)
            Dim result As New List(Of HullSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM dbo.HULL_SLIP WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Hull slip allocates for the claims handler queue.
        ''' </summary>
        Public Function FindHullSlipByPeriod2(ByVal lineCount As Integer) As List(Of HullSlipImporterRow)
            Dim result As New List(Of HullSlipImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM dbo.HULL_SLIP WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New HullSlipImporterRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
