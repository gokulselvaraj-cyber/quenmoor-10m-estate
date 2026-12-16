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

    ''' <summary>Project statement record as stored by the back office.</summary>
    Public Class ProjectStatementCalculatorRow
        Public Property StatementNo As String
        Public Property ProjectRef As String
        Public Property LineCount As Integer
        Public Property PortOfLoading As String
        Public Property ContainerCount As Integer
        Public Property StatusCode As String
        Public Property CargoClass As String
        Public Property ExpiryDate As Date
        Public Property VesselName As String

    End Class

    ''' <summary>
    ''' Project statement reports on once the treaty year rolls over.
    ''' </summary>
    Public Class ProjectStatementCalculator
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
        ''' Project statement recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatementNo(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatementNo) Then
                problems.Add("Statement no is required")
            ElseIf rec.StatementNo.Length > 12 Then
                problems.Add("Statement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement validates for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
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
        ''' Project statement approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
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
        ''' Project statement approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectStatementByStatus(ByVal lineCount As Integer) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement reverses for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectStatementByStatus2(ByVal vesselName As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project statement approves ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectStatementByStatus3(ByVal statementNo As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE STATEMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statementNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectStatementByKey(ByVal statusCode As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement re-rates when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectStatementByPeriod(ByVal vesselName As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectStatementOpen(ByVal portOfLoading As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project statement archives for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLevy2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project statement reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading2(ByVal rec As ProjectStatementCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project statement validates for the claims handler queue.
        ''' </summary>
        Public Function FindProjectStatementOpen2(ByVal projectRef As String) As List(Of ProjectStatementCalculatorRow)
            Dim result As New List(Of ProjectStatementCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT STATEMENT_NO, PROJECT_REF, LINE_COUNT, PORT_OF_LOADING, CONTAINER_COUNT FROM dbo.PROJECT_STATEMENT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectStatementCalculatorRow()
                            rec.StatementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.LineCount = rdr.GetInt32(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.ContainerCount = rdr.GetInt32(4)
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
