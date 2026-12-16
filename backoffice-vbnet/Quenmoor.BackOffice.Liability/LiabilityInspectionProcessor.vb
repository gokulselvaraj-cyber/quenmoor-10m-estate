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

    ''' <summary>Liability inspection record as stored by the back office.</summary>
    Public Class LiabilityInspectionProcessorRow
        Public Property InspectionNo As String
        Public Property LiabilityRef As String
        Public Property NetAmount As Decimal
        Public Property CountryCode As String
        Public Property CurrencyCode As String
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property SurveyorRef As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability inspection approves so finance can reconcile.
    ''' </summary>
    Public Class LiabilityInspectionProcessor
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
        ''' Liability inspection extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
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
        ''' Liability inspection posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1999, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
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
        ''' Liability inspection posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection validates for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability inspection posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityInspectionByStatus(ByVal liabilityRef As String) As List(Of LiabilityInspectionProcessorRow)
            Dim result As New List(Of LiabilityInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM dbo.LIABILITY_INSPECTION WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability inspection allocates after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityInspectionByPeriod(ByVal countryCode As String) As List(Of LiabilityInspectionProcessorRow)
            Dim result As New List(Of LiabilityInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM dbo.LIABILITY_INSPECTION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability inspection flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability inspection allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityInspectionByPeriod2(ByVal inspectionNo As String) As List(Of LiabilityInspectionProcessorRow)
            Dim result As New List(Of LiabilityInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM dbo.LIABILITY_INSPECTION WHERE INSPECTION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inspectionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability inspection reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As LiabilityInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability inspection posts for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityInspectionByStatus2(ByVal liabilityRef As String) As List(Of LiabilityInspectionProcessorRow)
            Dim result As New List(Of LiabilityInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM dbo.LIABILITY_INSPECTION WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability inspection allocates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability inspection approves for the nightly close.
        ''' </summary>
        Public Function FindLiabilityInspectionByKey(ByVal inspectionNo As String) As List(Of LiabilityInspectionProcessorRow)
            Dim result As New List(Of LiabilityInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, LIABILITY_REF, NET_AMOUNT, COUNTRY_CODE, CURRENCY_CODE FROM dbo.LIABILITY_INSPECTION WHERE INSPECTION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inspectionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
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
