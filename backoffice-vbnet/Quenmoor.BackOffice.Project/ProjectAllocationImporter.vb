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

    ''' <summary>Project allocation record as stored by the back office.</summary>
    Public Class ProjectAllocationImporterRow
        Public Property AllocationNo As String
        Public Property ProjectRef As String
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property DeductibleAmount As Decimal
        Public Property BrokerRef As String
        Public Property ExpiryDate As Date
        Public Property InsuredName As String
        Public Property ContactEmail As String
        Public Property LineCount As Integer
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Project allocation posts when the vessel changes flag.
    ''' </summary>
    Public Class ProjectAllocationImporter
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
        ''' Project allocation extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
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
        ''' Project allocation flags for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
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
        ''' Project allocation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef2(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation loads for sanction screening.
        ''' </summary>
        Public Function FindProjectAllocationByStatus(ByVal brokerRef As String) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation flags for the claims handler queue.
        ''' </summary>
        Public Function FindProjectAllocationByKey(ByVal insuredName As String) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectAllocationByBroker(ByVal contactEmail As String) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation validates after the broker amends the slip.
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
        ''' Project allocation reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs3(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation reverses for the nightly close.
        ''' </summary>
        Public Function FindProjectAllocationByStatus2(ByVal reserveAmount As Decimal) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation posts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ProjectAllocationImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1994, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation extracts so finance can reconcile.
        ''' </summary>
        Public Function FindProjectAllocationByPeriod(ByVal reserveAmount As Decimal) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation screens for the nightly close.
        ''' </summary>
        Public Function FindProjectAllocationByStatus3(ByVal brokerRef As String) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project allocation extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindProjectAllocationByPeriod2(ByVal insuredName As String) As List(Of ProjectAllocationImporterRow)
            Dim result As New List(Of ProjectAllocationImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationImporterRow()
                            rec.AllocationNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.UpdatedTs = rdr.GetDateTime(2)
                            rec.LienFlag = rdr.GetBoolean(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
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
