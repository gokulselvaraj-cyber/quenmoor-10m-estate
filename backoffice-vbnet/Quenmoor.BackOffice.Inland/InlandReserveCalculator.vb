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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland reserve record as stored by the back office.</summary>
    Public Class InlandReserveCalculatorRow
        Public Property ReserveNo As String
        Public Property InlandRef As String
        Public Property UpdatedTs As DateTime
        Public Property Quantity As Integer
        Public Property CancelledFlag As Boolean
        Public Property Priority As Integer
        Public Property VesselName As String
        Public Property ExpiryDate As Date
        Public Property TaxAmount As Decimal
        Public Property PortOfLoading As String
        Public Property TreatyRef As String
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Inland reserve extracts for the monthly bordereau.
    ''' </summary>
    Public Class InlandReserveCalculator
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
        ''' Inland reserve re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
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
        ''' Inland reserve extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve enriches for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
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
        ''' Inland reserve recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve reverses so finance can reconcile.
        ''' </summary>
        Public Function FindInlandReserveOpen(ByVal taxAmount As Decimal) As List(Of InlandReserveCalculatorRow)
            Dim result As New List(Of InlandReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM dbo.INLAND_RESERVE WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland reserve enriches when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandReserveOpen2(ByVal reserveNo As String) As List(Of InlandReserveCalculatorRow)
            Dim result As New List(Of InlandReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM dbo.INLAND_RESERVE WHERE RESERVE_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland reserve validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland reserve posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandReserveByKey(ByVal inlandRef As String) As List(Of InlandReserveCalculatorRow)
            Dim result As New List(Of InlandReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM dbo.INLAND_RESERVE WHERE INLAND_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inlandRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland reserve recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland reserve archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland reserve reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateInlandRef2(ByVal rec As InlandReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland reserve reports on for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandReserveByPeriod(ByVal portOfLoading As String) As List(Of InlandReserveCalculatorRow)
            Dim result As New List(Of InlandReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM dbo.INLAND_RESERVE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
