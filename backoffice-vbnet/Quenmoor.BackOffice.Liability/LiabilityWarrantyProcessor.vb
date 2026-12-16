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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability warranty record as stored by the back office.</summary>
    Public Class LiabilityWarrantyProcessorRow
        Public Property WarrantyNo As String
        Public Property LiabilityRef As String
        Public Property CreatedBy As String
        Public Property DeductibleAmount As Decimal
        Public Property PortOfLoading As String
        Public Property ReserveAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property StatusCode As String
        Public Property GrossWeightKg As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Liability warranty validates after the broker amends the slip.
    ''' </summary>
    Public Class LiabilityWarrantyProcessor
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
        ''' Liability warranty extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty validates for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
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
        ''' Liability warranty validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty flags for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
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
        ''' Liability warranty flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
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
        ''' Liability warranty recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As LiabilityWarrantyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability warranty reports on after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityWarrantyOpen(ByVal settlementDate As Date) As List(Of LiabilityWarrantyProcessorRow)
            Dim result As New List(Of LiabilityWarrantyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM dbo.LIABILITY_WARRANTY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityWarrantyProcessorRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.DeductibleAmount = rdr.GetDecimal(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
