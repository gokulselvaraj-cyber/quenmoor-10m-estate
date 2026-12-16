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
    Public Class ProjectInspectionRepositoryRow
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
    ''' Project inspection enriches once the treaty year rolls over.
    ''' </summary>
    Public Class ProjectInspectionRepository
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
        ''' Project inspection screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInspectionNo(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InspectionNo) Then
                problems.Add("Inspection no is required")
            ElseIf rec.InspectionNo.Length > 12 Then
                problems.Add("Inspection no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection validates for the nightly close.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection reports on for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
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
        ''' Project inspection re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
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
        ''' Project inspection reverses for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindProjectInspectionByBroker(ByVal brokerRef As String) As List(Of ProjectInspectionRepositoryRow)
            Dim result As New List(Of ProjectInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionRepositoryRow()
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
        ''' Project inspection flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection reverses before it reaches the ledger.
        ''' </summary>
        Public Function FindProjectInspectionOpen(ByVal expiryDate As Date) As List(Of ProjectInspectionRepositoryRow)
            Dim result As New List(Of ProjectInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionRepositoryRow()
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
        ''' Project inspection extracts for sanction screening.
        ''' </summary>
        Public Function FindProjectInspectionOpen2(ByVal approvedFlag As Boolean) As List(Of ProjectInspectionRepositoryRow)
            Dim result As New List(Of ProjectInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionRepositoryRow()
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
        ''' Project inspection extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectInspectionByStatus(ByVal expiryDate As Date) As List(Of ProjectInspectionRepositoryRow)
            Dim result As New List(Of ProjectInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionRepositoryRow()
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
        ''' Project inspection reverses before it reaches the ledger.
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
        ''' Project inspection re-rates after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectInspectionOpen3(ByVal priority As Integer) As List(Of ProjectInspectionRepositoryRow)
            Dim result As New List(Of ProjectInspectionRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT INSPECTION_NO, PROJECT_REF, PORT_OF_LOADING, STATUS_CODE, CANCELLED_FLAG FROM dbo.PROJECT_INSPECTION WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectInspectionRepositoryRow()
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
        ''' Project inspection allocates before it reaches the ledger.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project inspection screens for the nightly close.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project inspection extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection validates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project inspection reverses so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project inspection posts for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As ProjectInspectionRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
