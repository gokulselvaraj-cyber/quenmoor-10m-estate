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
    Public Class ProjectAllocationServiceRow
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
    ''' Project allocation screens ahead of the audit cut-off.
    ''' </summary>
    Public Class ProjectAllocationService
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
        ''' Project allocation flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateAllocationNo(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AllocationNo) Then
                problems.Add("Allocation no is required")
            ElseIf rec.AllocationNo.Length > 12 Then
                problems.Add("Allocation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation screens for sanction screening.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 10 Then
                problems.Add("Project ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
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
        ''' Project allocation allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation screens for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project allocation loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateDeductibleAmount2(ByVal rec As ProjectAllocationServiceRow) As List(Of String)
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
        ''' Project allocation extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectAllocationOpen(ByVal expiryDate As Date) As List(Of ProjectAllocationServiceRow)
            Dim result As New List(Of ProjectAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationServiceRow()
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
        ''' Project allocation allocates for sanction screening.
        ''' </summary>
        Public Function FindProjectAllocationOpen2(ByVal insuredName As String) As List(Of ProjectAllocationServiceRow)
            Dim result As New List(Of ProjectAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationServiceRow()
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
        ''' Project allocation reverses for the nightly close.
        ''' </summary>
        Public Function FindProjectAllocationByKey(ByVal expiryDate As Date) As List(Of ProjectAllocationServiceRow)
            Dim result As New List(Of ProjectAllocationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM dbo.PROJECT_ALLOCATION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectAllocationServiceRow()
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
