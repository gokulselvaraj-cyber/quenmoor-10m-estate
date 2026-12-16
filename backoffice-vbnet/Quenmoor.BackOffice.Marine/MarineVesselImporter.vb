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

    ''' <summary>Marine vessel record as stored by the back office.</summary>
    Public Class MarineVesselImporterRow
        Public Property VesselNo As String
        Public Property MarineRef As String
        Public Property Remarks As String
        Public Property VoyageRef As String
        Public Property ContainerCount As Integer
        Public Property GrossWeightKg As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property CreatedBy As String
        Public Property SumInsured As Decimal
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Marine vessel allocates before it reaches the ledger.
    ''' </summary>
    Public Class MarineVesselImporter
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
        ''' Marine vessel flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel approves for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel enriches for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel enriches for the claims handler queue.
        ''' </summary>
        Public Function FindMarineVesselByPeriod(ByVal currencyCode As String) As List(Of MarineVesselImporterRow)
            Dim result As New List(Of MarineVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM dbo.MARINE_VESSEL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine vessel recalculates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Marine vessel allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As MarineVesselImporterRow) As List(Of String)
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
        ''' Marine vessel extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindMarineVesselByStatus(ByVal vesselName As String) As List(Of MarineVesselImporterRow)
            Dim result As New List(Of MarineVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM dbo.MARINE_VESSEL WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine vessel reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName2(ByVal rec As MarineVesselImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine vessel re-rates for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine vessel recalculates for the nightly close.
        ''' </summary>
        Public Function FindMarineVesselByKey(ByVal remarks As String) As List(Of MarineVesselImporterRow)
            Dim result As New List(Of MarineVesselImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, MARINE_REF, REMARKS, VOYAGE_REF, CONTAINER_COUNT FROM dbo.MARINE_VESSEL WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineVesselImporterRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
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
