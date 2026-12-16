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

    ''' <summary>Inland inspection record as stored by the back office.</summary>
    Public Class InlandInspectionProcessorRow
        Public Property InspectionNo As String
        Public Property InlandRef As String
        Public Property CountryCode As String
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property LineCount As Integer
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property StatusCode As String
        Public Property SurveyorRef As String

    End Class

    ''' <summary>
    ''' Inland inspection loads once the treaty year rolls over.
    ''' </summary>
    Public Class InlandInspectionProcessor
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
        ''' Inland inspection enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection validates for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection archives for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection posts for sanction screening.
        ''' </summary>
        Public Function FindInlandInspectionByBroker(ByVal lineCount As Integer) As List(Of InlandInspectionProcessorRow)
            Dim result As New List(Of InlandInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, INLAND_REF, COUNTRY_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.INLAND_INSPECTION WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland inspection enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection allocates for the nightly close.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland inspection re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindInlandInspectionByKey(ByVal countryCode As String) As List(Of InlandInspectionProcessorRow)
            Dim result As New List(Of InlandInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, INLAND_REF, COUNTRY_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.INLAND_INSPECTION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland inspection reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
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
        ''' Inland inspection posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As InlandInspectionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland inspection reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland inspection extracts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland inspection flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandInspectionByStatus(ByVal reserveAmount As Decimal) As List(Of InlandInspectionProcessorRow)
            Dim result As New List(Of InlandInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, INLAND_REF, COUNTRY_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.INLAND_INSPECTION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland inspection validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Inland inspection re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindInlandInspectionByKey2(ByVal containerCount As Integer) As List(Of InlandInspectionProcessorRow)
            Dim result As New List(Of InlandInspectionProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, INLAND_REF, COUNTRY_CODE, RESERVE_AMOUNT, SUM_INSURED FROM dbo.INLAND_INSPECTION WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandInspectionProcessorRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.ReserveAmount = rdr.GetDecimal(3)
                            rec.SumInsured = rdr.GetDecimal(4)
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
