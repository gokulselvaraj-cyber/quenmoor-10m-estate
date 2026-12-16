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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance shipment record as stored by the back office.</summary>
    Public Class ReinsuranceShipmentProcessorRow
        Public Property ShipmentNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date
        Public Property Priority As Integer
        Public Property ContactEmail As String
        Public Property CancelledFlag As Boolean
        Public Property SurveyorRef As String
        Public Property PerilCode As String

    End Class

    ''' <summary>
    ''' Reinsurance shipment archives for the quarter-end accrual.
    ''' </summary>
    Public Class ReinsuranceShipmentProcessor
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
        ''' Reinsurance shipment enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateShipmentNo(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ShipmentNo) Then
                problems.Add("Shipment no is required")
            ElseIf rec.ShipmentNo.Length > 12 Then
                problems.Add("Shipment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2003, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment reports on for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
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
        ''' Reinsurance shipment enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment flags for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance shipment flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceShipmentOpen(ByVal contactEmail As String) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance shipment screens when the vessel changes flag.
        ''' </summary>
        Public Function FindReinsuranceShipmentByStatus(ByVal cancelledFlag As Boolean) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance shipment recalculates for the nightly close.
        ''' </summary>
        Public Function FindReinsuranceShipmentByKey(ByVal cancelledFlag As Boolean) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance shipment reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceShipmentByStatus2(ByVal reinsuranceRef As String) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance shipment reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateNetAmount2(ByVal rec As ReinsuranceShipmentProcessorRow) As List(Of String)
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
        ''' Reinsurance shipment approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindReinsuranceShipmentByKey2(ByVal contactEmail As String) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance shipment loads for sanction screening.
        ''' </summary>
        Public Function FindReinsuranceShipmentByBroker(ByVal contactEmail As String) As List(Of ReinsuranceShipmentProcessorRow)
            Dim result As New List(Of ReinsuranceShipmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM dbo.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceShipmentProcessorRow()
                            rec.ShipmentNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.NetAmount = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
