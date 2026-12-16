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
    Public Class MarineHoldServiceRow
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
    ''' Marine hold recalculates once the treaty year rolls over.
    ''' </summary>
    Public Class MarineHoldService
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
        ''' Marine hold enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold allocates for the nightly close.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineHoldServiceRow) As List(Of String)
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
        ''' Marine hold extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold archives for the nightly close.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2009, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold screens for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1992, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold validates for the nightly close.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As MarineHoldServiceRow) As List(Of String)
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
        ''' Marine hold recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2003, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold recalculates after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineHoldOpen(ByVal cancelledFlag As Boolean) As List(Of MarineHoldServiceRow)
            Dim result As New List(Of MarineHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.MARINE_HOLD WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineHoldServiceRow()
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
        ''' Marine hold posts after the broker amends the slip.
        ''' </summary>
        Public Function FindMarineHoldByKey(ByVal ratePct As Decimal) As List(Of MarineHoldServiceRow)
            Dim result As New List(Of MarineHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.MARINE_HOLD WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineHoldServiceRow()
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
        ''' Marine hold approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2001, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold extracts for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine hold validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindMarineHoldByStatus(ByVal cancelledFlag As Boolean) As List(Of MarineHoldServiceRow)
            Dim result As New List(Of MarineHoldServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM dbo.MARINE_HOLD WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineHoldServiceRow()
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
        ''' Marine hold enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine hold re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold flags for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As MarineHoldServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine hold reconciles when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
