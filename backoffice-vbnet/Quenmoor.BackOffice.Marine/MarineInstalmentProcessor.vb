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

    ''' <summary>Marine instalment record as stored by the back office.</summary>
    Public Class MarineInstalmentProcessorRow
        Public Property InstalmentNo As String
        Public Property MarineRef As String
        Public Property CancelledFlag As Boolean
        Public Property SurveyorRef As String
        Public Property ExpiryDate As Date
        Public Property BrokerRef As String
        Public Property CreatedTs As DateTime
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property ContactEmail As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Marine instalment posts once the treaty year rolls over.
    ''' </summary>
    Public Class MarineInstalmentProcessor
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
        ''' Marine instalment screens for the nightly close.
        ''' </summary>
        Private Function ValidateInstalmentNo(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InstalmentNo) Then
                problems.Add("Instalment no is required")
            ElseIf rec.InstalmentNo.Length > 12 Then
                problems.Add("Instalment no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment loads for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1995, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment screens ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1995, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment recalculates for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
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
        ''' Marine instalment archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 250000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment validates before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineInstalmentByBroker(ByVal surveyorRef As String) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePriority2(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindMarineInstalmentByPeriod(ByVal expiryDate As Date) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineInstalmentByKey(ByVal contactEmail As String) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineInstalmentByBroker2(ByVal cancelledFlag As Boolean) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine instalment re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePriority3(ByVal rec As MarineInstalmentProcessorRow) As List(Of String)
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
        ''' Marine instalment reports on for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineInstalmentOpen(ByVal deductibleAmount As Decimal) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineInstalmentByKey2(ByVal createdTs As DateTime) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine instalment extracts for sanction screening.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine instalment flags ahead of the audit cut-off.
        ''' </summary>
        Public Function FindMarineInstalmentByKey3(ByVal contactEmail As String) As List(Of MarineInstalmentProcessorRow)
            Dim result As New List(Of MarineInstalmentProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM dbo.MARINE_INSTALMENT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineInstalmentProcessorRow()
                            rec.InstalmentNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
