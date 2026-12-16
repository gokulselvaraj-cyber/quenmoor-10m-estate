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

    ''' <summary>Marine deductible record as stored by the back office.</summary>
    Public Class MarineDeductibleImporterRow
        Public Property DeductibleNo As String
        Public Property MarineRef As String
        Public Property CreatedBy As String
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property SumInsured As Decimal
        Public Property UpdatedTs As DateTime
        Public Property StatusCode As String
        Public Property ReserveAmount As Decimal
        Public Property InsuredName As String
        Public Property PortOfDischarge As String
        Public Property CancelledFlag As Boolean
        Public Property GrossAmount As Decimal
        Public Property Priority As Integer

    End Class

    ''' <summary>
    ''' Marine deductible reverses for the claims handler queue.
    ''' </summary>
    Public Class MarineDeductibleImporter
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
        ''' Marine deductible enriches for sanction screening.
        ''' </summary>
        Private Function ValidateDeductibleNo(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DeductibleNo) Then
                problems.Add("Deductible no is required")
            ElseIf rec.DeductibleNo.Length > 12 Then
                problems.Add("Deductible no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible enriches for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 12 Then
                problems.Add("Marine ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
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
        ''' Marine deductible enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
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
        ''' Marine deductible validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible archives for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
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
        ''' Marine deductible reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible posts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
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
        ''' Marine deductible allocates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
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
        ''' Marine deductible extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As MarineDeductibleImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine deductible approves for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineDeductibleByBroker(ByVal statusCode As String) As List(Of MarineDeductibleImporterRow)
            Dim result As New List(Of MarineDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM dbo.MARINE_DEDUCTIBLE WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine deductible reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineDeductibleByStatus(ByVal priority As Integer) As List(Of MarineDeductibleImporterRow)
            Dim result As New List(Of MarineDeductibleImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEDUCTIBLE_NO, MARINE_REF, CREATED_BY, CREATED_TS, LINE_COUNT FROM dbo.MARINE_DEDUCTIBLE WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineDeductibleImporterRow()
                            rec.DeductibleNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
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
