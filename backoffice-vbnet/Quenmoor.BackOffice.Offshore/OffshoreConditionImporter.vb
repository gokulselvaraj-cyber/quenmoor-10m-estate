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

    ''' <summary>Offshore condition record as stored by the back office.</summary>
    Public Class OffshoreConditionImporterRow
        Public Property ConditionNo As String
        Public Property OffshoreRef As String
        Public Property SurveyorRef As String
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal
        Public Property Priority As Integer
        Public Property CancelledFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Offshore condition enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class OffshoreConditionImporter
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
        ''' Offshore condition reverses for sanction screening.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition re-rates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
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
        ''' Offshore condition recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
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
        ''' Offshore condition validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition validates for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 250000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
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
        ''' Offshore condition re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition screens for the monthly bordereau.
        ''' </summary>
        Public Function FindOffshoreConditionByBroker(ByVal createdBy As String) As List(Of OffshoreConditionImporterRow)
            Dim result As New List(Of OffshoreConditionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_CONDITION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreConditionImporterRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore condition reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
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
        ''' Offshore condition reverses when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreConditionByPeriod(ByVal offshoreRef As String) As List(Of OffshoreConditionImporterRow)
            Dim result As New List(Of OffshoreConditionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_CONDITION WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreConditionImporterRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore condition validates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Offshore condition validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore condition allocates for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore condition recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreConditionOpen(ByVal grossAmount As Decimal) As List(Of OffshoreConditionImporterRow)
            Dim result As New List(Of OffshoreConditionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_CONDITION WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreConditionImporterRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore condition loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As OffshoreConditionImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore condition reports on for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore condition flags after the broker amends the slip.
        ''' </summary>
        Public Function FindOffshoreConditionByStatus(ByVal createdBy As String) As List(Of OffshoreConditionImporterRow)
            Dim result As New List(Of OffshoreConditionImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM dbo.OFFSHORE_CONDITION WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreConditionImporterRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.PortOfDischarge = rdr.GetString(4)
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
