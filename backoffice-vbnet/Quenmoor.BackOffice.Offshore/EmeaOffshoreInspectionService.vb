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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore inspection record as stored by the back office.</summary>
    Public Class EmeaOffshoreInspectionServiceRow
        Public Property InspectionNo As String
        Public Property OffshoreRef As String
        Public Property PerilCode As String
        Public Property SumInsured As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property GrossWeightKg As Decimal
        Public Property ReserveAmount As Decimal
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property BrokerRef As String
        Public Property ContainerCount As Integer
        Public Property TaxAmount As Decimal
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Emea offshore inspection screens for the monthly bordereau.
    ''' </summary>
    Public Class EmeaOffshoreInspectionService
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
        ''' Emea offshore inspection validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection archives for the nightly close.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection extracts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection loads ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection approves for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaOffshoreInspectionByBroker(ByVal statusCode As String) As List(Of EmeaOffshoreInspectionServiceRow)
            Dim result As New List(Of EmeaOffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, PERIL_CODE, SUM_INSURED, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_OFFSHORE_INSPECTION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore inspection reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection screens for sanction screening.
        ''' </summary>
        Public Function FindEmeaOffshoreInspectionByStatus(ByVal containerCount As Integer) As List(Of EmeaOffshoreInspectionServiceRow)
            Dim result As New List(Of EmeaOffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, PERIL_CODE, SUM_INSURED, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_OFFSHORE_INSPECTION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore inspection extracts so finance can reconcile.
        ''' </summary>
        Public Function CalculateReserve3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea offshore inspection re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode3(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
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
        ''' Emea offshore inspection reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateReserve4(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore inspection validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode4(ByVal rec As EmeaOffshoreInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore inspection allocates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaOffshoreInspectionByKey(ByVal perilCode As String) As List(Of EmeaOffshoreInspectionServiceRow)
            Dim result As New List(Of EmeaOffshoreInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, PERIL_CODE, SUM_INSURED, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_OFFSHORE_INSPECTION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
