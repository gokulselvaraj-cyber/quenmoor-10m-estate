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

    ''' <summary>Offshore surveyor record as stored by the back office.</summary>
    Public Class OffshoreSurveyorCalculatorRow
        Public Property SurveyorNo As String
        Public Property OffshoreRef As String
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer
        Public Property PortOfDischarge As String
        Public Property CreatedBy As String
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal
        Public Property TreatyRef As String
        Public Property CargoClass As String
        Public Property LienFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property DeductibleAmount As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Offshore surveyor approves before it reaches the ledger.
    ''' </summary>
    Public Class OffshoreSurveyorCalculator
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
        ''' Offshore surveyor screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor archives for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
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
        ''' Offshore surveyor archives for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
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
        ''' Offshore surveyor approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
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
        ''' Offshore surveyor recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore surveyor posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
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
        ''' Offshore surveyor reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore surveyor reports on for sanction screening.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore surveyor recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSurveyorByStatus(ByVal lineCount As Integer) As List(Of OffshoreSurveyorCalculatorRow)
            Dim result As New List(Of OffshoreSurveyorCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_SURVEYOR WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSurveyorCalculatorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore surveyor screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreSurveyorByKey(ByVal lienFlag As Boolean) As List(Of OffshoreSurveyorCalculatorRow)
            Dim result As New List(Of OffshoreSurveyorCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_SURVEYOR WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSurveyorCalculatorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore surveyor flags for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreSurveyorByPeriod(ByVal deductibleAmount As Decimal) As List(Of OffshoreSurveyorCalculatorRow)
            Dim result As New List(Of OffshoreSurveyorCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreSurveyorCalculatorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore surveyor archives for the nightly close.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore surveyor reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As OffshoreSurveyorCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
