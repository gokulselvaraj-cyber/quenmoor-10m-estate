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

    ''' <summary>Project inspection record as stored by the back office.</summary>
    Public Class ProjectInspectionServiceRow
        Public Property InspectionNo As String
        Public Property ProjectRef As String
        Public Property PortOfLoading As String
        Public Property StatusCode As String
        Public Property CancelledFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property ApprovedFlag As Boolean
        Public Property SumInsured As Decimal
        Public Property CountryCode As String
        Public Property BrokerRef As String
        Public Property Priority As Integer
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Project inspection enriches for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectInspectionService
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
        ''' Project inspection flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection allocates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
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
        ''' Project inspection screens for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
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
        ''' Project inspection reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1991, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindProjectInspectionOpen(ByVal sumInsured As Decimal) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE SUM_INSURED = @p", conn)
                    cmd.Parameters.AddWithValue("@p", sumInsured)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection validates for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As ProjectInspectionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection approves for the monthly bordereau.
        ''' </summary>
        Public Function FindProjectInspectionByStatus(ByVal brokerRef As String) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection archives so finance can reconcile.
        ''' </summary>
        Public Function FindProjectInspectionByStatus2(ByVal approvedFlag As Boolean) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection flags so finance can reconcile.
        ''' </summary>
        Public Function FindProjectInspectionOpen2(ByVal cancelledFlag As Boolean) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection reports on so finance can reconcile.
        ''' </summary>
        Public Function FindProjectInspectionOpen3(ByVal cancelledFlag As Boolean) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection enriches for sanction screening.
        ''' </summary>
        Public Function FindProjectInspectionByStatus3(ByVal projectRef As String) As List(Of ProjectInspectionServiceRow)
            Dim result As New List(Of ProjectInspectionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionServiceRow()
                            rec.InspectionNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.StatusCode = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project inspection reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
