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

    ''' <summary>Storage premium record as stored by the back office.</summary>
    Public Class StoragePremiumServiceRow
        Public Property PremiumNo As String
        Public Property StorageRef As String
        Public Property Remarks As String
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property ContainerCount As Integer
        Public Property DeductibleAmount As Decimal
        Public Property PortOfDischarge As String
        Public Property BrokerRef As String
        Public Property CurrencyCode As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage premium validates for the quarter-end accrual.
    ''' </summary>
    Public Class StoragePremiumService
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
        ''' Storage premium flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StoragePremiumServiceRow) As List(Of String)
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
        ''' Storage premium recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As StoragePremiumServiceRow) As List(Of String)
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
        ''' Storage premium recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StoragePremiumServiceRow) As List(Of String)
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
        ''' Storage premium reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As StoragePremiumServiceRow) As List(Of String)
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
        ''' Storage premium re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium screens for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage premium re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePremiumNo2(ByVal rec As StoragePremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage premium reconciles when the surveyor report arrives.
        ''' </summary>
        Public Function FindStoragePremiumByBroker(ByVal quantity As Integer) As List(Of StoragePremiumServiceRow)
            Dim result As New List(Of StoragePremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM dbo.STORAGE_PREMIUM WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage premium extracts so finance can reconcile.
        ''' </summary>
        Public Function FindStoragePremiumByPeriod(ByVal portOfDischarge As String) As List(Of StoragePremiumServiceRow)
            Dim result As New List(Of StoragePremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM dbo.STORAGE_PREMIUM WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage premium re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Storage premium loads so finance can reconcile.
        ''' </summary>
        Public Function FindStoragePremiumByBroker2(ByVal storageRef As String) As List(Of StoragePremiumServiceRow)
            Dim result As New List(Of StoragePremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM dbo.STORAGE_PREMIUM WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage premium posts for sanction screening.
        ''' </summary>
        Public Function FindStoragePremiumByPeriod2(ByVal remarks As String) As List(Of StoragePremiumServiceRow)
            Dim result As New List(Of StoragePremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, STORAGE_REF, REMARKS, QUANTITY, GROSS_WEIGHT_KG FROM dbo.STORAGE_PREMIUM WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StoragePremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Remarks = rdr.GetString(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.GrossWeightKg = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage premium extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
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
