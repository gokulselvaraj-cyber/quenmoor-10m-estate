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

    ''' <summary>Project endorsement record as stored by the back office.</summary>
    Public Class ProjectEndorsementProcessorRow
        Public Property EndorsementNo As String
        Public Property ProjectRef As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property GrossAmount As Decimal
        Public Property LienFlag As Boolean
        Public Property Remarks As String
        Public Property CancelledFlag As Boolean
        Public Property Quantity As Integer
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Project endorsement re-rates so finance can reconcile.
    ''' </summary>
    Public Class ProjectEndorsementProcessor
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
        ''' Project endorsement screens for sanction screening.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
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
        ''' Project endorsement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateProjectRef2(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectEndorsementByPeriod(ByVal updatedTs As DateTime) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project endorsement archives for the claims handler queue.
        ''' </summary>
        Public Function FindProjectEndorsementOpen(ByVal cancelledFlag As Boolean) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project endorsement screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectEndorsementByPeriod2(ByVal grossAmount As Decimal) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE GROSS_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project endorsement validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectEndorsementByKey(ByVal cargoClass As String) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project endorsement extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectEndorsementByBroker(ByVal projectRef As String) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project endorsement validates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project endorsement flags for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project endorsement enriches for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project endorsement flags when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Project endorsement allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As ProjectEndorsementProcessorRow) As List(Of String)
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
        ''' Project endorsement posts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectEndorsementByBroker2(ByVal projectRef As String) As List(Of ProjectEndorsementProcessorRow)
            Dim result As New List(Of ProjectEndorsementProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, PROJECT_REF, STATUS_CODE, UPDATED_TS, GROSS_AMOUNT FROM dbo.PROJECT_ENDORSEMENT WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectEndorsementProcessorRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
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
