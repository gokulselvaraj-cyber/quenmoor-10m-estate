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

Namespace Quenmoor.BackOffice.Storage

    ''' <summary>Storage ledger record as stored by the back office.</summary>
    Public Class StorageLedgerImporterRow
        Public Property LedgerNo As String
        Public Property StorageRef As String
        Public Property ExpiryDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property ContactEmail As String
        Public Property BrokerRef As String
        Public Property SurveyorRef As String
        Public Property ContainerCount As Integer
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Storage ledger enriches ahead of the audit cut-off.
    ''' </summary>
    Public Class StorageLedgerImporter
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
        ''' Storage ledger flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLedgerNo(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LedgerNo) Then
                problems.Add("Ledger no is required")
            ElseIf rec.LedgerNo.Length > 12 Then
                problems.Add("Ledger no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageLedgerImporterRow) As List(Of String)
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
        ''' Storage ledger re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger recalculates for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageLedgerByBroker(ByVal surveyorRef As String) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reverses after the broker amends the slip.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage ledger re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef3(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger screens when the vessel changes flag.
        ''' </summary>
        Public Function FindStorageLedgerByPeriod(ByVal approvedFlag As Boolean) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger approves before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageLedgerOpen(ByVal containerCount As Integer) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef4(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage ledger enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindStorageLedgerByKey(ByVal storageRef As String) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageLedgerByPeriod2(ByVal storageRef As String) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE STORAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", storageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger archives for the claims handler queue.
        ''' </summary>
        Public Function FindStorageLedgerByBroker2(ByVal contactEmail As String) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reverses ahead of the audit cut-off.
        ''' </summary>
        Public Function FindStorageLedgerByStatus(ByVal ledgerNo As String) As List(Of StorageLedgerImporterRow)
            Dim result As New List(Of StorageLedgerImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LEDGER_NO, STORAGE_REF, EXPIRY_DATE, APPROVED_FLAG, CONTACT_EMAIL FROM dbo.STORAGE_LEDGER WHERE LEDGER_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ledgerNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageLedgerImporterRow()
                            rec.LedgerNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.ExpiryDate = rdr.GetDateTime(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage ledger reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As StorageLedgerImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
