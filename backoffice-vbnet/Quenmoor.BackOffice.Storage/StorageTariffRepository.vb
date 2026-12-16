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

    ''' <summary>Storage tariff record as stored by the back office.</summary>
    Public Class StorageTariffRepositoryRow
        Public Property TariffNo As String
        Public Property StorageRef As String
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property PortOfDischarge As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property LienFlag As Boolean
        Public Property PortOfLoading As String
        Public Property GrossWeightKg As Decimal
        Public Property GrossAmount As Decimal
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Storage tariff flags for the nightly close.
    ''' </summary>
    Public Class StorageTariffRepository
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
        ''' Storage tariff approves for sanction screening.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff archives for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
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
        ''' Storage tariff extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage tariff reconciles for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage tariff validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage tariff allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageTariffByPeriod(ByVal cargoClass As String) As List(Of StorageTariffRepositoryRow)
            Dim result As New List(Of StorageTariffRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.STORAGE_TARIFF WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTariffRepositoryRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateReserve2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage tariff reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindStorageTariffByStatus(ByVal remarks As String) As List(Of StorageTariffRepositoryRow)
            Dim result As New List(Of StorageTariffRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.STORAGE_TARIFF WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTariffRepositoryRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage tariff archives ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage tariff reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage tariff screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As StorageTariffRepositoryRow) As List(Of String)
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
        ''' Storage tariff extracts when the surveyor report arrives.
        ''' </summary>
        Public Function FindStorageTariffByPeriod2(ByVal portOfDischarge As String) As List(Of StorageTariffRepositoryRow)
            Dim result As New List(Of StorageTariffRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, STORAGE_REF, VOYAGE_REF, REMARKS, PORT_OF_DISCHARGE FROM dbo.STORAGE_TARIFF WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageTariffRepositoryRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VoyageRef = rdr.GetString(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
