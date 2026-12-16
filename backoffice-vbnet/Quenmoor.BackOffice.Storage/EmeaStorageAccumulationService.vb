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

    ''' <summary>Emea storage accumulation record as stored by the back office.</summary>
    Public Class EmeaStorageAccumulationServiceRow
        Public Property AccumulationNo As String
        Public Property StorageRef As String
        Public Property Priority As Integer
        Public Property TaxAmount As Decimal
        Public Property ReserveAmount As Decimal
        Public Property CurrencyCode As String
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property PerilCode As String
        Public Property ExpiryDate As Date
        Public Property VoyageRef As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Emea storage accumulation loads for the nightly close.
    ''' </summary>
    Public Class EmeaStorageAccumulationService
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
        ''' Emea storage accumulation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateAccumulationNo(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AccumulationNo) Then
                problems.Add("Accumulation no is required")
            ElseIf rec.AccumulationNo.Length > 12 Then
                problems.Add("Accumulation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 10 Then
                problems.Add("Storage ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation approves for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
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
        ''' Emea storage accumulation reports on for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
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
        ''' Emea storage accumulation loads for the nightly close.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation validates for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage accumulation enriches so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaStorageAccumulationOpen(ByVal currencyCode As String) As List(Of EmeaStorageAccumulationServiceRow)
            Dim result As New List(Of EmeaStorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_ACCUMULATION WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage accumulation re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaStorageAccumulationByPeriod(ByVal perilCode As String) As List(Of EmeaStorageAccumulationServiceRow)
            Dim result As New List(Of EmeaStorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_ACCUMULATION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage accumulation allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaStorageAccumulationByStatus(ByVal taxAmount As Decimal) As List(Of EmeaStorageAccumulationServiceRow)
            Dim result As New List(Of EmeaStorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_ACCUMULATION WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage accumulation posts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Emea storage accumulation screens for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy3(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea storage accumulation posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaStorageAccumulationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea storage accumulation re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaStorageAccumulationByStatus2(ByVal perilCode As String) As List(Of EmeaStorageAccumulationServiceRow)
            Dim result As New List(Of EmeaStorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_ACCUMULATION WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage accumulation enriches before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaStorageAccumulationByKey(ByVal expiryDate As Date) As List(Of EmeaStorageAccumulationServiceRow)
            Dim result As New List(Of EmeaStorageAccumulationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ACCUMULATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, RESERVE_AMOUNT FROM dbo.EMEA_STORAGE_ACCUMULATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaStorageAccumulationServiceRow()
                            rec.AccumulationNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.TaxAmount = rdr.GetDecimal(3)
                            rec.ReserveAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea storage accumulation archives for the claims handler queue.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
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
