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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine shipment record as stored by the back office.</summary>
    Public Class MarineShipmentServiceRow
        Public Property ShipmentNo As String
        Public Property MarineRef As String
        Public Property Priority As Integer
        Public Property SumInsured As Decimal
        Public Property GrossAmount As Decimal
        Public Property BrokerRef As String
        Public Property ApprovedFlag As Boolean
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property Remarks As String
        Public Property CountryCode As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Marine shipment reverses when the vessel changes flag.
    ''' </summary>
    Public Class MarineShipmentService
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
        ''' Marine shipment recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment archives so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineShipmentServiceRow) As List(Of String)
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
        ''' Marine shipment reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineShipmentServiceRow) As List(Of String)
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
        ''' Marine shipment validates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment reverses for the nightly close.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineShipmentServiceRow) As List(Of String)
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
        ''' Marine shipment screens for sanction screening.
        ''' </summary>
        Public Function FindMarineShipmentByKey(ByVal approvedFlag As Boolean) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine shipment recalculates for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine shipment extracts for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As MarineShipmentServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1998, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine shipment extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineShipmentByKey2(ByVal grossAmount As Decimal) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine shipment reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineShipmentByPeriod(ByVal countryCode As String) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineShipmentByBroker(ByVal grossWeightKg As Decimal) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment screens once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineShipmentOpen(ByVal sumInsured As Decimal) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment reverses for the claims handler queue.
        ''' </summary>
        Public Function FindMarineShipmentByBroker2(ByVal remarks As String) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine shipment re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineShipmentOpen2(ByVal shipmentNo As String) As List(Of MarineShipmentServiceRow)
            Dim result As New List(Of MarineShipmentServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM dbo.MARINE_SHIPMENT WHERE SHIPMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", shipmentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineShipmentServiceRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.SumInsured = rdr.GetDecimal(3)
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
