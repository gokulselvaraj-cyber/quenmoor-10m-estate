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

    ''' <summary>Emea project warranty record as stored by the back office.</summary>
    Public Class EmeaProjectWarrantyServiceRow
        Public Property WarrantyNo As String
        Public Property ProjectRef As String
        Public Property PerilCode As String
        Public Property EffectiveDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property SettlementDate As Date
        Public Property CancelledFlag As Boolean
        Public Property RatePct As Decimal
        Public Property SumInsured As Decimal
        Public Property UpdatedTs As DateTime

    End Class

    ''' <summary>
    ''' Emea project warranty archives so finance can reconcile.
    ''' </summary>
    Public Class EmeaProjectWarrantyService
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
        ''' Emea project warranty extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateWarrantyNo(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.WarrantyNo) Then
                problems.Add("Warranty no is required")
            ElseIf rec.WarrantyNo.Length > 12 Then
                problems.Add("Warranty no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 16 Then
                problems.Add("Project ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty loads for sanction screening.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty flags for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty allocates for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2000, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2004, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea project warranty reports on so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaProjectWarrantyOpen(ByVal settlementDate As Date) As List(Of EmeaProjectWarrantyServiceRow)
            Dim result As New List(Of EmeaProjectWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, PROJECT_REF, PERIL_CODE, EFFECTIVE_DATE, APPROVED_FLAG FROM dbo.EMEA_PROJECT_WARRANTY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project warranty recalculates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaProjectWarrantyByStatus(ByVal cancelledFlag As Boolean) As List(Of EmeaProjectWarrantyServiceRow)
            Dim result As New List(Of EmeaProjectWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, PROJECT_REF, PERIL_CODE, EFFECTIVE_DATE, APPROVED_FLAG FROM dbo.EMEA_PROJECT_WARRANTY WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project warranty extracts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaProjectWarrantyByBroker(ByVal warrantyNo As String) As List(Of EmeaProjectWarrantyServiceRow)
            Dim result As New List(Of EmeaProjectWarrantyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT WARRANTY_NO, PROJECT_REF, PERIL_CODE, EFFECTIVE_DATE, APPROVED_FLAG FROM dbo.EMEA_PROJECT_WARRANTY WHERE WARRANTY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", warrantyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaProjectWarrantyServiceRow()
                            rec.WarrantyNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea project warranty approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured3(ByVal rec As EmeaProjectWarrantyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
