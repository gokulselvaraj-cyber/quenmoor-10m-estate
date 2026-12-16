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

    ''' <summary>Project excess record as stored by the back office.</summary>
    Public Class ProjectExcessProcessorRow
        Public Property ExcessNo As String
        Public Property ProjectRef As String
        Public Property RatePct As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property ReserveAmount As Decimal
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property StatusCode As String
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property InsuredName As String
        Public Property SettlementDate As Date
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Project excess re-rates for the quarter-end accrual.
    ''' </summary>
    Public Class ProjectExcessProcessor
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
        ''' Project excess posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExcessNo(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project excess re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess archives for sanction screening.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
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
        ''' Project excess posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1994, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project excess allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Project excess validates for sanction screening.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project excess enriches so finance can reconcile.
        ''' </summary>
        Public Function FindProjectExcessByKey(ByVal lienFlag As Boolean) As List(Of ProjectExcessProcessorRow)
            Dim result As New List(Of ProjectExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM dbo.PROJECT_EXCESS WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project excess reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindProjectExcessByBroker(ByVal effectiveDate As Date) As List(Of ProjectExcessProcessorRow)
            Dim result As New List(Of ProjectExcessProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCESS_NO, PROJECT_REF, RATE_PCT, APPROVED_FLAG, CONTAINER_COUNT FROM dbo.PROJECT_EXCESS WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectExcessProcessorRow()
                            rec.ExcessNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.ApprovedFlag = rdr.GetBoolean(3)
                            rec.ContainerCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project excess extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project excess loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateExcessNo2(ByVal rec As ProjectExcessProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExcessNo) Then
                problems.Add("Excess no is required")
            ElseIf rec.ExcessNo.Length > 12 Then
                problems.Add("Excess no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
