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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine lineslip record as stored by the back office.</summary>
    Public Class MarineLineslipCalculatorRow
        Public Property LineslipNo As String
        Public Property MarineRef As String
        Public Property LineCount As Integer
        Public Property Remarks As String
        Public Property SurveyorRef As String
        Public Property SumInsured As Decimal
        Public Property ContainerCount As Integer
        Public Property Priority As Integer
        Public Property ReserveAmount As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Marine lineslip reports on ahead of the audit cut-off.
    ''' </summary>
    Public Class MarineLineslipCalculator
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
        ''' Marine lineslip allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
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
        ''' Marine lineslip re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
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
        ''' Marine lineslip reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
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
        ''' Marine lineslip reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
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
        ''' Marine lineslip enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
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
        ''' Marine lineslip re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineslipNo2(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineLineslipByBroker(ByVal remarks As String) As List(Of MarineLineslipCalculatorRow)
            Dim result As New List(Of MarineLineslipCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM dbo.MARINE_LINESLIP WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineLineslipCalculatorRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.Remarks = rdr.GetString(3)
                            rec.SurveyorRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine lineslip loads for sanction screening.
        ''' </summary>
        Private Function ValidateLineslipNo3(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateLineslipNo4(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine lineslip re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineslipNo5(ByVal rec As MarineLineslipCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
