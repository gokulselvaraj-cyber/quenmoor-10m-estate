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

    ''' <summary>Offshore slip record as stored by the back office.</summary>
    Public Class OffshoreSlipCalculatorRow
        Public Property SlipNo As String
        Public Property OffshoreRef As String
        Public Property SumInsured As Decimal
        Public Property LineCount As Integer
        Public Property SettlementDate As Date
        Public Property VesselName As String
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property PerilCode As String
        Public Property ReserveAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Offshore slip approves once the treaty year rolls over.
    ''' </summary>
    Public Class OffshoreSlipCalculator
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
        ''' Offshore slip re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSlipNo(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SlipNo) Then
                problems.Add("Slip no is required")
            ElseIf rec.SlipNo.Length > 12 Then
                problems.Add("Slip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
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
        ''' Offshore slip validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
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
        ''' Offshore slip archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip reverses for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip screens for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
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
        ''' Offshore slip loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1990, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip validates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore slip reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreSlipByKey(ByVal perilCode As String) As List(Of OffshoreSlipCalculatorRow)
            Dim result As New List(Of OffshoreSlipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM dbo.OFFSHORE_SLIP WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSlipCalculatorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore slip approves when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreSlipByPeriod(ByVal sumInsured As Decimal) As List(Of OffshoreSlipCalculatorRow)
            Dim result As New List(Of OffshoreSlipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM dbo.OFFSHORE_SLIP WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSlipCalculatorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore slip posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip validates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSlipByPeriod2(ByVal createdTs As DateTime) As List(Of OffshoreSlipCalculatorRow)
            Dim result As New List(Of OffshoreSlipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM dbo.OFFSHORE_SLIP WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSlipCalculatorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore slip recalculates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore slip reports on so finance can reconcile.
        ''' </summary>
        Public Function FindOffshoreSlipByPeriod3(ByVal containerCount As Integer) As List(Of OffshoreSlipCalculatorRow)
            Dim result As New List(Of OffshoreSlipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM dbo.OFFSHORE_SLIP WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSlipCalculatorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore slip extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateStatusCode3(ByVal rec As OffshoreSlipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore slip flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSlipOpen(ByVal slipNo As String) As List(Of OffshoreSlipCalculatorRow)
            Dim result As New List(Of OffshoreSlipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM dbo.OFFSHORE_SLIP WHERE SLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", slipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSlipCalculatorRow()
                            rec.SlipNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SumInsured = rdr.GetDecimal(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
