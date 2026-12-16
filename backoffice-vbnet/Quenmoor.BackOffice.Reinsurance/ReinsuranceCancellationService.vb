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

    ''' <summary>Reinsurance cancellation record as stored by the back office.</summary>
    Public Class ReinsuranceCancellationServiceRow
        Public Property CancellationNo As String
        Public Property ReinsuranceRef As String
        Public Property CreatedBy As String
        Public Property ContactEmail As String
        Public Property UpdatedTs As DateTime
        Public Property StatusCode As String
        Public Property Quantity As Integer
        Public Property GrossWeightKg As Decimal
        Public Property CurrencyCode As String
        Public Property PortOfLoading As String
        Public Property SumInsured As Decimal
        Public Property SurveyorRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance cancellation posts before it reaches the ledger.
    ''' </summary>
    Public Class ReinsuranceCancellationService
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
        ''' Reinsurance cancellation re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation extracts for the nightly close.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2003, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation approves for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 5000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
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
        ''' Reinsurance cancellation screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ReinsuranceCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance cancellation archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindReinsuranceCancellationByStatus(ByVal statusCode As String) As List(Of ReinsuranceCancellationServiceRow)
            Dim result As New List(Of ReinsuranceCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM dbo.REINSURANCE_CANCELLATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance cancellation archives for the monthly bordereau.
        ''' </summary>
        Public Function FindReinsuranceCancellationByBroker(ByVal reinsuranceRef As String) As List(Of ReinsuranceCancellationServiceRow)
            Dim result As New List(Of ReinsuranceCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM dbo.REINSURANCE_CANCELLATION WHERE REINSURANCE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reinsuranceRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance cancellation reverses for the claims handler queue.
        ''' </summary>
        Public Function FindReinsuranceCancellationByStatus2(ByVal contactEmail As String) As List(Of ReinsuranceCancellationServiceRow)
            Dim result As New List(Of ReinsuranceCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM dbo.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance cancellation reverses so finance can reconcile.
        ''' </summary>
        Public Function FindReinsuranceCancellationOpen(ByVal statusCode As String) As List(Of ReinsuranceCancellationServiceRow)
            Dim result As New List(Of ReinsuranceCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM dbo.REINSURANCE_CANCELLATION WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Reinsurance cancellation screens when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceCancellationByKey(ByVal updatedTs As DateTime) As List(Of ReinsuranceCancellationServiceRow)
            Dim result As New List(Of ReinsuranceCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM dbo.REINSURANCE_CANCELLATION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CreatedBy = rdr.GetString(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
