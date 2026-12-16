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

    ''' <summary>Storage inspection record as stored by the back office.</summary>
    Public Class StorageInspectionRepositoryRow
        Public Property InspectionNo As String
        Public Property StorageRef As String
        Public Property VesselName As String
        Public Property SumInsured As Decimal
        Public Property Remarks As String
        Public Property EffectiveDate As Date
        Public Property GrossAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property TreatyRef As String
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String
        Public Property ReserveAmount As Decimal
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Storage inspection reports on after the broker amends the slip.
    ''' </summary>
    Public Class StorageInspectionRepository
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
        ''' Storage inspection reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection posts for the nightly close.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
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
        ''' Storage inspection reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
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
        ''' Storage inspection validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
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
        ''' Storage inspection archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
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
        ''' Storage inspection enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageInspectionOpen(ByVal cargoClass As String) As List(Of StorageInspectionRepositoryRow)
            Dim result As New List(Of StorageInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM dbo.STORAGE_INSPECTION WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInspectionRepositoryRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage inspection posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInspectionNo2(ByVal rec As StorageInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage inspection approves so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage inspection flags for the nightly close.
        ''' </summary>
        Public Function FindStorageInspectionByPeriod(ByVal remarks As String) As List(Of StorageInspectionRepositoryRow)
            Dim result As New List(Of StorageInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, STORAGE_REF, VESSEL_NAME, SUM_INSURED, REMARKS FROM dbo.STORAGE_INSPECTION WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageInspectionRepositoryRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.VesselName = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.Remarks = rdr.GetString(4)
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
