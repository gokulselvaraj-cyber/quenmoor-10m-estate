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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project tariff record as stored by the back office.</summary>
    Public Class ProjectTariffProcessorRow
        Public Property TariffNo As String
        Public Property ProjectRef As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property LineCount As Integer
        Public Property TaxAmount As Decimal
        Public Property SettlementDate As Date
        Public Property Quantity As Integer
        Public Property CreatedBy As String
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Project tariff archives for sanction screening.
    ''' </summary>
    Public Class ProjectTariffProcessor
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
        ''' Project tariff posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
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
        ''' Project tariff approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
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
        ''' Project tariff allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff validates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectTariffOpen(ByVal createdBy As String) As List(Of ProjectTariffProcessorRow)
            Dim result As New List(Of ProjectTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, PERIL_CODE, SURVEYOR_REF, LINE_COUNT FROM dbo.PROJECT_TARIFF WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project tariff enriches for sanction screening.
        ''' </summary>
        Public Function FindProjectTariffOpen2(ByVal taxAmount As Decimal) As List(Of ProjectTariffProcessorRow)
            Dim result As New List(Of ProjectTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, PERIL_CODE, SURVEYOR_REF, LINE_COUNT FROM dbo.PROJECT_TARIFF WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project tariff reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As ProjectTariffProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project tariff recalculates when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectTariffByPeriod(ByVal priority As Integer) As List(Of ProjectTariffProcessorRow)
            Dim result As New List(Of ProjectTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, PERIL_CODE, SURVEYOR_REF, LINE_COUNT FROM dbo.PROJECT_TARIFF WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project tariff validates so finance can reconcile.
        ''' </summary>
        Public Function FindProjectTariffByStatus(ByVal quantity As Integer) As List(Of ProjectTariffProcessorRow)
            Dim result As New List(Of ProjectTariffProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, PROJECT_REF, PERIL_CODE, SURVEYOR_REF, LINE_COUNT FROM dbo.PROJECT_TARIFF WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectTariffProcessorRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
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
