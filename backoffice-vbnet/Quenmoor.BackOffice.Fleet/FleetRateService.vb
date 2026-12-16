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

    ''' <summary>Fleet rate record as stored by the back office.</summary>
    Public Class FleetRateServiceRow
        Public Property RateNo As String
        Public Property FleetRef As String
        Public Property UpdatedTs As DateTime
        Public Property InsuredName As String
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Fleet rate reconciles for sanction screening.
    ''' </summary>
    Public Class FleetRateService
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
        ''' Fleet rate reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRateNo(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RateNo) Then
                problems.Add("Rate no is required")
            ElseIf rec.RateNo.Length > 12 Then
                problems.Add("Rate no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 12 Then
                problems.Add("Fleet ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate extracts for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As FleetRateServiceRow) As List(Of String)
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
        ''' Fleet rate reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As FleetRateServiceRow) As List(Of String)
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
        ''' Fleet rate re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As FleetRateServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet rate approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As FleetRateServiceRow) As List(Of String)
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
        ''' Fleet rate flags before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetRateByKey(ByVal insuredName As String) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate archives for the monthly bordereau.
        ''' </summary>
        Public Function FindFleetRateByPeriod(ByVal statusCode As String) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate posts so finance can reconcile.
        ''' </summary>
        Public Function FindFleetRateByPeriod2(ByVal rateNo As String) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE RATE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", rateNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindFleetRateOpen(ByVal deductibleAmount As Decimal) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindFleetRateByKey2(ByVal deductibleAmount As Decimal) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetRateOpen2(ByVal updatedTs As DateTime) As List(Of FleetRateServiceRow)
            Dim result As New List(Of FleetRateServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RATE_NO, FLEET_REF, UPDATED_TS, INSURED_NAME, DEDUCTIBLE_AMOUNT FROM dbo.FLEET_RATE WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetRateServiceRow()
                            rec.RateNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet rate extracts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
