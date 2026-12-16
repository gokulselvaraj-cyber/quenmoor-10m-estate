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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo bordereau record as stored by the back office.</summary>
    Public Class CargoBordereauServiceRow
        Public Property BordereauNo As String
        Public Property CargoRef As String
        Public Property DeductibleAmount As Decimal
        Public Property StatusCode As String
        Public Property CreatedBy As String
        Public Property CancelledFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property PortOfDischarge As String
        Public Property InsuredName As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Cargo bordereau allocates once the treaty year rolls over.
    ''' </summary>
    Public Class CargoBordereauService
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
        ''' Cargo bordereau reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateBordereauNo(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BordereauNo) Then
                problems.Add("Bordereau no is required")
            ElseIf rec.BordereauNo.Length > 12 Then
                problems.Add("Bordereau no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As CargoBordereauServiceRow) As List(Of String)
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
        ''' Cargo bordereau reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoBordereauServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo bordereau flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As CargoBordereauServiceRow) As List(Of String)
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
        ''' Cargo bordereau allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoBordereauByBroker(ByVal updatedTs As DateTime) As List(Of CargoBordereauServiceRow)
            Dim result As New List(Of CargoBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM dbo.CARGO_BORDEREAU WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo bordereau allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindCargoBordereauByPeriod(ByVal createdBy As String) As List(Of CargoBordereauServiceRow)
            Dim result As New List(Of CargoBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM dbo.CARGO_BORDEREAU WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo bordereau flags for the claims handler queue.
        ''' </summary>
        Public Function FindCargoBordereauByPeriod2(ByVal grossWeightKg As Decimal) As List(Of CargoBordereauServiceRow)
            Dim result As New List(Of CargoBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM dbo.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo bordereau recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindCargoBordereauByStatus(ByVal grossWeightKg As Decimal) As List(Of CargoBordereauServiceRow)
            Dim result As New List(Of CargoBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM dbo.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo bordereau reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoBordereauOpen(ByVal grossWeightKg As Decimal) As List(Of CargoBordereauServiceRow)
            Dim result As New List(Of CargoBordereauServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BORDEREAU_NO, CARGO_REF, DEDUCTIBLE_AMOUNT, STATUS_CODE, CREATED_BY FROM dbo.CARGO_BORDEREAU WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoBordereauServiceRow()
                            rec.BordereauNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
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
