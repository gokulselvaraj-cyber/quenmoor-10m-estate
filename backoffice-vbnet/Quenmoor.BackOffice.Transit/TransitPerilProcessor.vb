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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit peril record as stored by the back office.</summary>
    Public Class TransitPerilProcessorRow
        Public Property PerilNo As String
        Public Property TransitRef As String
        Public Property CreatedBy As String
        Public Property PortOfLoading As String
        Public Property PerilCode As String
        Public Property ApprovedFlag As Boolean
        Public Property CreatedTs As DateTime
        Public Property VoyageRef As String
        Public Property Priority As Integer
        Public Property CargoClass As String
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Transit peril flags before it reaches the ledger.
    ''' </summary>
    Public Class TransitPerilProcessor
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
        ''' Transit peril extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePerilNo(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilNo) Then
                problems.Add("Peril no is required")
            ElseIf rec.PerilNo.Length > 12 Then
                problems.Add("Peril no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril reports on for the nightly close.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 10 Then
                problems.Add("Transit ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril archives for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 100000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril posts for sanction screening.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As TransitPerilProcessorRow) As List(Of String)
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
        ''' Transit peril approves after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitPerilOpen(ByVal perilNo As String) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE PERIL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril loads after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitPerilByStatus(ByVal priority As Integer) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril validates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit peril loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitPerilByPeriod(ByVal approvedFlag As Boolean) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril recalculates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Transit peril extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindTransitPerilByPeriod2(ByVal priority As Integer) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As TransitPerilProcessorRow) As List(Of String)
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
        ''' Transit peril approves for the claims handler queue.
        ''' </summary>
        Public Function FindTransitPerilByPeriod3(ByVal perilCode As String) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril flags for the claims handler queue.
        ''' </summary>
        Public Function FindTransitPerilByStatus2(ByVal createdBy As String) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit peril approves for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As TransitPerilProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit peril re-rates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitPerilByKey(ByVal perilNo As String) As List(Of TransitPerilProcessorRow)
            Dim result As New List(Of TransitPerilProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PERIL_NO, TRANSIT_REF, CREATED_BY, PORT_OF_LOADING, PERIL_CODE FROM dbo.TRANSIT_PERIL WHERE PERIL_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitPerilProcessorRow()
                            rec.PerilNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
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
