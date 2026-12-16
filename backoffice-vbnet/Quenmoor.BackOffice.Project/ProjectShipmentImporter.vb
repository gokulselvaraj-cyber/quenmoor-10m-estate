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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project shipment record as stored by the back office.</summary>
    Public Class ProjectShipmentImporterRow
        Public Property ShipmentNo As String
        Public Property ProjectRef As String
        Public Property EffectiveDate As Date
        Public Property SumInsured As Decimal
        Public Property LineCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property NetAmount As Decimal
        Public Property CargoClass As String
        Public Property ReserveAmount As Decimal
        Public Property VesselName As String
        Public Property DeductibleAmount As Decimal
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Project shipment reverses for the claims handler queue.
    ''' </summary>
    Public Class ProjectShipmentImporter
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
        ''' Project shipment validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project shipment recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project shipment extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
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
        ''' Project shipment reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectShipmentByBroker(ByVal deductibleAmount As Decimal) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment flags for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectShipmentByPeriod(ByVal netAmount As Decimal) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project shipment re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project shipment enriches for the claims handler queue.
        ''' </summary>
        Public Function FindProjectShipmentByStatus(ByVal cargoClass As String) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectShipmentByBroker2(ByVal effectiveDate As Date) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment flags when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectShipmentByBroker3(ByVal cargoClass As String) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment flags when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectShipmentByStatus2(ByVal vesselName As String) As List(Of ProjectShipmentImporterRow)
            Dim result As New List(Of ProjectShipmentImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, PROJECT_REF, EFFECTIVE_DATE, SUM_INSURED, LINE_COUNT FROM dbo.PROJECT_SHIPMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectShipmentImporterRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project shipment validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As ProjectShipmentImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
