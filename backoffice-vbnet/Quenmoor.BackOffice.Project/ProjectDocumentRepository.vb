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

    ''' <summary>Project document record as stored by the back office.</summary>
    Public Class ProjectDocumentRepositoryRow
        Public Property DocumentNo As String
        Public Property ProjectRef As String
        Public Property UpdatedTs As DateTime
        Public Property SumInsured As Decimal
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property CancelledFlag As Boolean
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property BrokerRef As String
        Public Property TaxAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property Quantity As Integer

    End Class

    ''' <summary>
    ''' Project document screens before it reaches the ledger.
    ''' </summary>
    Public Class ProjectDocumentRepository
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
        ''' Project document extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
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
        ''' Project document flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reconciles for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document approves for sanction screening.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project document enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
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
        ''' Project document flags for sanction screening.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project document reverses for the nightly close.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectDocumentRepositoryRow) As List(Of String)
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
        ''' Project document archives before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectDocumentByPeriod(ByVal remarks As String) As List(Of ProjectDocumentRepositoryRow)
            Dim result As New List(Of ProjectDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM dbo.PROJECT_DOCUMENT WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDocumentRepositoryRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project document archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectDocumentByPeriod2(ByVal createdBy As String) As List(Of ProjectDocumentRepositoryRow)
            Dim result As New List(Of ProjectDocumentRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, PROJECT_REF, UPDATED_TS, SUM_INSURED, CREATED_BY FROM dbo.PROJECT_DOCUMENT WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectDocumentRepositoryRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedBy = rdr.GetString(4)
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
