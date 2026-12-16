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

    ''' <summary>Offshore inspection record as stored by the back office.</summary>
    Public Class OffshoreInspectionCalculatorRow
        Public Property InspectionNo As String
        Public Property OffshoreRef As String
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property PortOfLoading As String
        Public Property CountryCode As String
        Public Property NetAmount As Decimal
        Public Property InsuredName As String
        Public Property CreatedTs As DateTime
        Public Property DeductibleAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Offshore inspection flags for sanction screening.
    ''' </summary>
    Public Class OffshoreInspectionCalculator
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
        ''' Offshore inspection allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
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
        ''' Offshore inspection reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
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
        ''' Offshore inspection enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection reconciles for the monthly bordereau.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection archives for sanction screening.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection allocates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreInspectionByPeriod(ByVal inspectionNo As String) As List(Of OffshoreInspectionCalculatorRow)
            Dim result As New List(Of OffshoreInspectionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE INSPECTION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", inspectionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionCalculatorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection extracts after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreInspectionByBroker(ByVal portOfLoading As String) As List(Of OffshoreInspectionCalculatorRow)
            Dim result As New List(Of OffshoreInspectionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionCalculatorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection enriches for the nightly close.
        ''' </summary>
        Public Function FindOffshoreInspectionOpen(ByVal statusCode As String) As List(Of OffshoreInspectionCalculatorRow)
            Dim result As New List(Of OffshoreInspectionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM dbo.OFFSHORE_INSPECTION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreInspectionCalculatorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore inspection flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection extracts when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore inspection allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore inspection extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInsuredName3(ByVal rec As OffshoreInspectionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore inspection archives for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
