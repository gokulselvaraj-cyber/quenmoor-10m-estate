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

    ''' <summary>Project commission record as stored by the back office.</summary>
    Public Class ProjectCommissionServiceRow
        Public Property CommissionNo As String
        Public Property ProjectRef As String
        Public Property NetAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property CreatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Project commission enriches when the surveyor report arrives.
    ''' </summary>
    Public Class ProjectCommissionService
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
        ''' Project commission reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCommissionNo(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CommissionNo) Then
                problems.Add("Commission no is required")
            ElseIf rec.CommissionNo.Length > 12 Then
                problems.Add("Commission no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission posts for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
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
        ''' Project commission loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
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
        ''' Project commission allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project commission validates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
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
        ''' Project commission flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission flags for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2010, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project commission loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectCommissionByStatus(ByVal createdTs As DateTime) As List(Of ProjectCommissionServiceRow)
            Dim result As New List(Of ProjectCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_COMMISSION WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project commission re-rates for the nightly close.
        ''' </summary>
        Public Function FindProjectCommissionByBroker(ByVal projectRef As String) As List(Of ProjectCommissionServiceRow)
            Dim result As New List(Of ProjectCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_COMMISSION WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project commission validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As ProjectCommissionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project commission enriches for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectCommissionOpen(ByVal netAmount As Decimal) As List(Of ProjectCommissionServiceRow)
            Dim result As New List(Of ProjectCommissionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM dbo.PROJECT_COMMISSION WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectCommissionServiceRow()
                            rec.CommissionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.CreatedTs = rdr.GetDateTime(4)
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
