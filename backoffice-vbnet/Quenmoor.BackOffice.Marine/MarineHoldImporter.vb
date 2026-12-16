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

    ''' <summary>Marine hold record as stored by the back office.</summary>
    Public Class MarineHoldImporterRow
        Public Property HoldNo As String
        Public Property MarineRef As String
        Public Property PerilCode As String
        Public Property SurveyorRef As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property RatePct As Decimal
        Public Property SettlementDate As Date
        Public Property NetAmount As Decimal
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date
        Public Property EffectiveDate As Date
        Public Property TreatyRef As String
        Public Property SumInsured As Decimal

    End Class

    ''' <summary>
    ''' Marine hold reverses for the claims handler queue.
    ''' </summary>
    Public Class MarineHoldImporter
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
        ''' Marine hold enriches for sanction screening.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold flags for the nightly close.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1991, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineHoldImporterRow) As List(Of String)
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
        ''' Marine hold re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold loads for sanction screening.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold extracts when the vessel changes flag.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine hold archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineHoldByBroker(ByVal netAmount As Decimal) As List(Of MarineHoldImporterRow)
            Dim result As New List(Of MarineHoldImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.MARINE_HOLD WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineHoldImporterRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine hold extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSumInsured2(ByVal rec As MarineHoldImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 250000000 Then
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
