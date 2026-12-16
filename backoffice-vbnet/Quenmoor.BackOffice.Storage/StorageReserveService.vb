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

    ''' <summary>Storage reserve record as stored by the back office.</summary>
    Public Class StorageReserveServiceRow
        Public Property ReserveNo As String
        Public Property StorageRef As String
        Public Property SettlementDate As Date
        Public Property Remarks As String
        Public Property CurrencyCode As String
        Public Property SumInsured As Decimal
        Public Property InsuredName As String
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property CargoClass As String
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage reserve allocates when the vessel changes flag.
    ''' </summary>
    Public Class StorageReserveService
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
        ''' Storage reserve screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As StorageReserveServiceRow) As List(Of String)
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
        ''' Storage reserve recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1997, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As StorageReserveServiceRow) As List(Of String)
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
        ''' Storage reserve screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageReserveByPeriod(ByVal insuredName As String) As List(Of StorageReserveServiceRow)
            Dim result As New List(Of StorageReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM dbo.STORAGE_RESERVE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reserve flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef2(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reserve loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As StorageReserveServiceRow) As List(Of String)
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
        ''' Storage reserve flags for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName3(ByVal rec As StorageReserveServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage reserve validates before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageReserveByBroker(ByVal remarks As String) As List(Of StorageReserveServiceRow)
            Dim result As New List(Of StorageReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM dbo.STORAGE_RESERVE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage reserve loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reserve screens when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reserve extracts for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage reserve validates for the claims handler queue.
        ''' </summary>
        Public Function FindStorageReserveByKey(ByVal remarks As String) As List(Of StorageReserveServiceRow)
            Dim result As New List(Of StorageReserveServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM dbo.STORAGE_RESERVE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageReserveServiceRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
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
