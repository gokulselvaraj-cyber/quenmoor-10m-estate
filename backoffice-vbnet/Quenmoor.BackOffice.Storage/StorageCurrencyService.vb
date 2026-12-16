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

    ''' <summary>Storage currency record as stored by the back office.</summary>
    Public Class StorageCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property StorageRef As String
        Public Property Priority As Integer
        Public Property StatusCode As String
        Public Property ContactEmail As String
        Public Property CreatedTs As DateTime
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property ContainerCount As Integer
        Public Property VoyageRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Storage currency re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class StorageCurrencyService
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
        ''' Storage currency recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStorageRef(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StorageRef) Then
                problems.Add("Storage ref is required")
            ElseIf rec.StorageRef.Length > 16 Then
                problems.Add("Storage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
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
        ''' Storage currency recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency allocates for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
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
        ''' Storage currency archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindStorageCurrencyByKey(ByVal contactEmail As String) As List(Of StorageCurrencyServiceRow)
            Dim result As New List(Of StorageCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, STORAGE_REF, PRIORITY, STATUS_CODE, CONTACT_EMAIL FROM dbo.STORAGE_CURRENCY WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage currency archives when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Storage currency reconciles so finance can reconcile.
        ''' </summary>
        Public Function FindStorageCurrencyByBroker(ByVal createdTs As DateTime) As List(Of StorageCurrencyServiceRow)
            Dim result As New List(Of StorageCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, STORAGE_REF, PRIORITY, STATUS_CODE, CONTACT_EMAIL FROM dbo.STORAGE_CURRENCY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Storage currency flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As StorageCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2006, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Storage currency loads before it reaches the ledger.
        ''' </summary>
        Public Function FindStorageCurrencyByBroker2(ByVal voyageRef As String) As List(Of StorageCurrencyServiceRow)
            Dim result As New List(Of StorageCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, STORAGE_REF, PRIORITY, STATUS_CODE, CONTACT_EMAIL FROM dbo.STORAGE_CURRENCY WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New StorageCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.StorageRef = rdr.GetString(1)
                            rec.Priority = rdr.GetInt32(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.ContactEmail = rdr.GetString(4)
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
