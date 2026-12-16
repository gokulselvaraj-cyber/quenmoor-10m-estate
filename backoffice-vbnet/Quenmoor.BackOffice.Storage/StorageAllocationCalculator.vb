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

    ''' <summary>Storage allocation record as stored by the back office.</summary>
    Public Class StorageAllocationCalculatorRow
        Public Property AllocationNo As String
        Public Property StorageRef As String
        Public Property UpdatedTs As DateTime
        Public Property GrossWeightKg As Decimal
        Public Property VoyageRef As String
        Public Property TaxAmount As Decimal
        Public Property SurveyorRef As String
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property ExpiryDate As Date
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Storage allocation flags when the surveyor report arrives.
    ''' </summary>
    Public Class StorageAllocationCalculator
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
        ''' Storage allocation flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation loads for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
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
        ''' Storage allocation recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation loads for sanction screening.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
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
        ''' Storage allocation posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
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
        ''' Storage allocation flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation allocates for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1997, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage allocation approves for the claims handler queue.
        ''' </summary>
        Public Function FindStorageAllocationByPeriod(ByVal voyageRef As String) As List(Of StorageAllocationCalculatorRow)
            Dim result As New List(Of StorageAllocationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM dbo.STORAGE_ALLOCATION WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAllocationCalculatorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage allocation recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As StorageAllocationCalculatorRow) As List(Of String)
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
        ''' Storage allocation reverses for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage allocation extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage allocation reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageAllocationByStatus(ByVal expiryDate As Date) As List(Of StorageAllocationCalculatorRow)
            Dim result As New List(Of StorageAllocationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM dbo.STORAGE_ALLOCATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageAllocationCalculatorRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.GrossWeightKg = rdr.GetDecimal(3)
                            rec.VoyageRef = rdr.GetString(4)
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
