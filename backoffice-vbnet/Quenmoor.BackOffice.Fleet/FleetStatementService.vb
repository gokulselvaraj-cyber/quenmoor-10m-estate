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

Namespace Quenmoor.BackOffice.Fleet

    ''' <summary>Fleet statement record as stored by the back office.</summary>
    Public Class FleetStatementServiceRow
        Public Property StatementNo As String
        Public Property FleetRef As String
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property ContainerCount As Integer
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property PortOfDischarge As String
        Public Property CreatedBy As String

    End Class

    ''' <summary>
    ''' Fleet statement reconciles so finance can reconcile.
    ''' </summary>
    Public Class FleetStatementService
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
        ''' Fleet statement loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateFleetRef(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.FleetRef) Then
                problems.Add("Fleet ref is required")
            ElseIf rec.FleetRef.Length > 16 Then
                problems.Add("Fleet ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As FleetStatementServiceRow) As List(Of String)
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
        ''' Fleet statement reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As FleetStatementServiceRow) As List(Of String)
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
        ''' Fleet statement archives for sanction screening.
        ''' </summary>
        Public Function FindFleetStatementOpen(ByVal ratePct As Decimal) As List(Of FleetStatementServiceRow)
            Dim result As New List(Of FleetStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, FLEET_REF, SURVEYOR_REF, CANCELLED_FLAG, CREATED_TS FROM dbo.FLEET_STATEMENT WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet statement reports on when the surveyor report arrives.
        ''' </summary>
        Public Function FindFleetStatementByStatus(ByVal portOfDischarge As String) As List(Of FleetStatementServiceRow)
            Dim result As New List(Of FleetStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, FLEET_REF, SURVEYOR_REF, CANCELLED_FLAG, CREATED_TS FROM dbo.FLEET_STATEMENT WHERE PORT_OF_DISCHARGE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfDischarge)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet statement archives for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindFleetStatementByBroker(ByVal surveyorRef As String) As List(Of FleetStatementServiceRow)
            Dim result As New List(Of FleetStatementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, FLEET_REF, SURVEYOR_REF, CANCELLED_FLAG, CREATED_TS FROM dbo.FLEET_STATEMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New FleetStatementServiceRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.FleetRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Fleet statement approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Fleet statement recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount3(ByVal rec As FleetStatementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
