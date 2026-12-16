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

    ''' <summary>Broker voyage record as stored by the back office.</summary>
    Public Class BrokerVoyageImporterRow
        Public Property VoyageNo As String
        Public Property BrokerRef As String
        Public Property CancelledFlag As Boolean
        Public Property SettlementDate As Date
        Public Property GrossAmount As Decimal
        Public Property SurveyorRef As String
        Public Property Remarks As String
        Public Property LineCount As Integer
        Public Property ContactEmail As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Broker voyage reconciles ahead of the audit cut-off.
    ''' </summary>
    Public Class BrokerVoyageImporter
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
        ''' Broker voyage archives for the nightly close.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage posts for the nightly close.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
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
        ''' Broker voyage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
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
        ''' Broker voyage flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage extracts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1994, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage approves for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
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
        ''' Broker voyage posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateGrossAmount2(ByVal rec As BrokerVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 100000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker voyage extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerVoyageOpen(ByVal treatyRef As String) As List(Of BrokerVoyageImporterRow)
            Dim result As New List(Of BrokerVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM dbo.BROKER_VOYAGE WHERE TREATY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", treatyRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.GrossAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker voyage enriches for sanction screening.
        ''' </summary>
        Public Function FindBrokerVoyageOpen2(ByVal remarks As String) As List(Of BrokerVoyageImporterRow)
            Dim result As New List(Of BrokerVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, BROKER_REF, CANCELLED_FLAG, SETTLEMENT_DATE, GROSS_AMOUNT FROM dbo.BROKER_VOYAGE WHERE REMARKS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", remarks)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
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
