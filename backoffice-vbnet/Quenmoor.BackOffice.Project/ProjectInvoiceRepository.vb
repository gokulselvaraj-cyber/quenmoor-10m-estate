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

    ''' <summary>Project invoice record as stored by the back office.</summary>
    Public Class ProjectInvoiceRepositoryRow
        Public Property InvoiceNo As String
        Public Property ProjectRef As String
        Public Property SurveyorRef As String
        Public Property NetAmount As Decimal
        Public Property TaxAmount As Decimal
        Public Property VoyageRef As String
        Public Property Quantity As Integer
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property ContactEmail As String
        Public Property RatePct As Decimal

    End Class

    ''' <summary>
    ''' Project invoice re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectInvoiceRepository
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
        ''' Project invoice flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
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
        ''' Project invoice posts for the nightly close.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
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
        ''' Project invoice archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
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
        ''' Project invoice approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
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
        ''' Project invoice recalculates so finance can reconcile.
        ''' </summary>
        Public Function FindProjectInvoiceByKey(ByVal effectiveDate As Date) As List(Of ProjectInvoiceRepositoryRow)
            Dim result As New List(Of ProjectInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM dbo.PROJECT_INVOICE WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project invoice reports on for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project invoice recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectInvoiceByBroker(ByVal netAmount As Decimal) As List(Of ProjectInvoiceRepositoryRow)
            Dim result As New List(Of ProjectInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM dbo.PROJECT_INVOICE WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project invoice approves so finance can reconcile.
        ''' </summary>
        Public Function FindProjectInvoiceOpen(ByVal createdTs As DateTime) As List(Of ProjectInvoiceRepositoryRow)
            Dim result As New List(Of ProjectInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM dbo.PROJECT_INVOICE WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project invoice posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTaxAmount2(ByVal rec As ProjectInvoiceRepositoryRow) As List(Of String)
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
        ''' Project invoice loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectInvoiceByKey2(ByVal portOfLoading As String) As List(Of ProjectInvoiceRepositoryRow)
            Dim result As New List(Of ProjectInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM dbo.PROJECT_INVOICE WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project invoice reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectInvoiceOpen2(ByVal projectRef As String) As List(Of ProjectInvoiceRepositoryRow)
            Dim result As New List(Of ProjectInvoiceRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM dbo.PROJECT_INVOICE WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInvoiceRepositoryRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.TaxAmount = rdr.GetDecimal(4)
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
