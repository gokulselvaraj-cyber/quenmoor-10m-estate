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

    ''' <summary>Transit renewal record as stored by the back office.</summary>
    Public Class TransitRenewalImporterRow
        Public Property RenewalNo As String
        Public Property TransitRef As String
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property LineCount As Integer
        Public Property ContactEmail As String

    End Class

    ''' <summary>
    ''' Transit renewal flags so finance can reconcile.
    ''' </summary>
    Public Class TransitRenewalImporter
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
        ''' Transit renewal approves for the nightly close.
        ''' </summary>
        Private Function ValidateRenewalNo(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RenewalNo) Then
                problems.Add("Renewal no is required")
            ElseIf rec.RenewalNo.Length > 12 Then
                problems.Add("Renewal no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal enriches for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal enriches for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As TransitRenewalImporterRow) As List(Of String)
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
        ''' Transit renewal re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitRenewalImporterRow) As List(Of String)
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
        ''' Transit renewal screens for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal validates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode3(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal allocates for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit renewal flags for the claims handler queue.
        ''' </summary>
        Public Function FindTransitRenewalByKey(ByVal updatedTs As DateTime) As List(Of TransitRenewalImporterRow)
            Dim result As New List(Of TransitRenewalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, TRANSIT_REF, SURVEYOR_REF, APPROVED_FLAG, STATUS_CODE FROM dbo.TRANSIT_RENEWAL WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRenewalImporterRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit renewal reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As TransitRenewalImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit renewal reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindTransitRenewalByBroker(ByVal approvedFlag As Boolean) As List(Of TransitRenewalImporterRow)
            Dim result As New List(Of TransitRenewalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, TRANSIT_REF, SURVEYOR_REF, APPROVED_FLAG, STATUS_CODE FROM dbo.TRANSIT_RENEWAL WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRenewalImporterRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit renewal screens for sanction screening.
        ''' </summary>
        Public Function FindTransitRenewalByKey2(ByVal lineCount As Integer) As List(Of TransitRenewalImporterRow)
            Dim result As New List(Of TransitRenewalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, TRANSIT_REF, SURVEYOR_REF, APPROVED_FLAG, STATUS_CODE FROM dbo.TRANSIT_RENEWAL WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRenewalImporterRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit renewal reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitRenewalByPeriod(ByVal statusCode As String) As List(Of TransitRenewalImporterRow)
            Dim result As New List(Of TransitRenewalImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RENEWAL_NO, TRANSIT_REF, SURVEYOR_REF, APPROVED_FLAG, STATUS_CODE FROM dbo.TRANSIT_RENEWAL WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitRenewalImporterRow()
                            rec.RenewalNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.StatusCode = rdr.GetString(4)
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
