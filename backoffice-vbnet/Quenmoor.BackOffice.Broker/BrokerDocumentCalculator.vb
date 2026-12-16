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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker document record as stored by the back office.</summary>
    Public Class BrokerDocumentCalculatorRow
        Public Property DocumentNo As String
        Public Property BrokerRef As String
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property PerilCode As String
        Public Property CreatedBy As String
        Public Property PortOfLoading As String
        Public Property Quantity As Integer
        Public Property Priority As Integer
        Public Property GrossAmount As Decimal
        Public Property ExpiryDate As Date

    End Class

    ''' <summary>
    ''' Broker document reports on so finance can reconcile.
    ''' </summary>
    Public Class BrokerDocumentCalculator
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
        ''' Broker document validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateDocumentNo(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document validates so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 10 Then
                problems.Add("Broker ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document archives so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document approves for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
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
        ''' Broker document validates for the nightly close.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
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
        ''' Broker document allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document loads for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document reverses for sanction screening.
        ''' </summary>
        Public Function FindBrokerDocumentByStatus(ByVal documentNo As String) As List(Of BrokerDocumentCalculatorRow)
            Dim result As New List(Of BrokerDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM dbo.BROKER_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker document archives when the surveyor report arrives.
        ''' </summary>
        Public Function FindBrokerDocumentByStatus2(ByVal documentNo As String) As List(Of BrokerDocumentCalculatorRow)
            Dim result As New List(Of BrokerDocumentCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DOCUMENT_NO, BROKER_REF, PORT_OF_DISCHARGE, TREATY_REF, PERIL_CODE FROM dbo.BROKER_DOCUMENT WHERE DOCUMENT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", documentNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerDocumentCalculatorRow()
                            rec.DocumentNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.PortOfDischarge = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.PerilCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker document recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker document reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateDocumentNo2(ByVal rec As BrokerDocumentCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DocumentNo) Then
                problems.Add("Document no is required")
            ElseIf rec.DocumentNo.Length > 12 Then
                problems.Add("Document no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
