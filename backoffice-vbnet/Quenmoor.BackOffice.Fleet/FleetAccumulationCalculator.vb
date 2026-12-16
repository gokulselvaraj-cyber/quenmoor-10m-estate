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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet accumulation record as stored by the back office.</summary>
    Public Class FleetAccumulationCalculatorRow
        Public Property AccumulationNo As String
        Public Property FleetRef As String
        Public Property LineCount As Integer
        Public Property VoyageRef As String
        Public Property CreatedTs As DateTime
        Public Property Quantity As Integer
        Public Property PerilCode As String
        Public Property CountryCode As String
        Public Property CancelledFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property SurveyorRef As String
        Public Property GrossWeightKg As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Fleet accumulation posts when the vessel changes flag.
    ''' </summary>
    Public Class FleetAccumulationCalculator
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
        ''' Fleet accumulation validates for the nightly close.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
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
        ''' Fleet accumulation validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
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
        ''' Fleet accumulation flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation extracts for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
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
        ''' Fleet accumulation allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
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
        ''' Fleet accumulation archives for sanction screening.
        ''' </summary>
        Private Function ValidateAccumulationNo2(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation validates for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet accumulation reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindFleetAccumulationByStatus(ByVal deductibleAmount As Decimal) As List(Of FleetAccumulationCalculatorRow)
            Dim result As New List(Of FleetAccumulationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM dbo.FLEET_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAccumulationCalculatorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet accumulation reconciles for the nightly close.
        ''' </summary>
        Public Function FindFleetAccumulationByPeriod(ByVal deductibleAmount As Decimal) As List(Of FleetAccumulationCalculatorRow)
            Dim result As New List(Of FleetAccumulationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM dbo.FLEET_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAccumulationCalculatorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet accumulation approves when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet accumulation allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateFleetRef2(ByVal rec As FleetAccumulationCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 10 Then
                problems.Add("Fleet ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet accumulation extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetAccumulationOpen(ByVal createdTs As DateTime) As List(Of FleetAccumulationCalculatorRow)
            Dim result As New List(Of FleetAccumulationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM dbo.FLEET_ACCUMULATION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAccumulationCalculatorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet accumulation enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Fleet accumulation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetAccumulationByKey(ByVal perilCode As String) As List(Of FleetAccumulationCalculatorRow)
            Dim result As New List(Of FleetAccumulationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM dbo.FLEET_ACCUMULATION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAccumulationCalculatorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet accumulation flags after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetAccumulationOpen2(ByVal quantity As Integer) As List(Of FleetAccumulationCalculatorRow)
            Dim result As New List(Of FleetAccumulationCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, FLEET_REF, LINE_COUNT, VOYAGE_REF, CREATED_TS FROM dbo.FLEET_ACCUMULATION WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetAccumulationCalculatorRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet accumulation posts ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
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
