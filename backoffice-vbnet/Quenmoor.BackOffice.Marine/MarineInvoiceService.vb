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

    ''' <summary>Marine invoice record as stored by the back office.</summary>
    Public Class MarineInvoiceServiceRow
        Public Property InvoiceNo As String
        Public Property MarineRef As String
        Public Property CreatedBy As String
        Public Property ContainerCount As Integer
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property PortOfDischarge As String
        Public Property NetAmount As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Marine invoice reverses before it reaches the ledger.
    ''' </summary>
    Public Class MarineInvoiceService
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
        ''' Marine invoice archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInvoiceNo(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InvoiceNo) Then
                problems.Add("Invoice no is required")
            ElseIf rec.InvoiceNo.Length > 12 Then
                problems.Add("Invoice no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice validates for sanction screening.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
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
        ''' Marine invoice re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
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
        ''' Marine invoice validates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice re-rates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine invoice loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineInvoiceByPeriod(ByVal createdBy As String) As List(Of MarineInvoiceServiceRow)
            Dim result As New List(Of MarineInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, MARINE_REF, CREATED_BY, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.MARINE_INVOICE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine invoice validates for the nightly close.
        ''' </summary>
        Public Function FindMarineInvoiceByKey(ByVal marineRef As String) As List(Of MarineInvoiceServiceRow)
            Dim result As New List(Of MarineInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, MARINE_REF, CREATED_BY, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.MARINE_INVOICE WHERE MARINE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", marineRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine invoice loads ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineInvoiceByBroker(ByVal containerCount As Integer) As List(Of MarineInvoiceServiceRow)
            Dim result As New List(Of MarineInvoiceServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INVOICE_NO, MARINE_REF, CREATED_BY, CONTAINER_COUNT, CONTACT_EMAIL FROM dbo.MARINE_INVOICE WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInvoiceServiceRow()
                            rec.InvoiceNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContainerCount = rdr.GetInt32(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine invoice screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As MarineInvoiceServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine invoice posts before it reaches the ledger.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
