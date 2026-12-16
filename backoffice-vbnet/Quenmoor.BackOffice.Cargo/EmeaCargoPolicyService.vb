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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Emea cargo policy record as stored by the back office.</summary>
    Public Class EmeaCargoPolicyServiceRow
        Public Property PolicyNo As String
        Public Property CargoRef As String
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property ApprovedFlag As Boolean
        Public Property CreatedBy As String
        Public Property GrossWeightKg As Decimal

    End Class

    ''' <summary>
    ''' Emea cargo policy screens for the nightly close.
    ''' </summary>
    Public Class EmeaCargoPolicyService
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
        ''' Emea cargo policy archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 10 Then
                problems.Add("Cargo ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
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
        ''' Emea cargo policy archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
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
        ''' Emea cargo policy approves for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea cargo policy posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateGrossWeightKg2(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy approves for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaCargoPolicyByStatus(ByVal cargoRef As String) As List(Of EmeaCargoPolicyServiceRow)
            Dim result As New List(Of EmeaCargoPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, CARGO_REF, SURVEYOR_REF, SETTLEMENT_DATE, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_CARGO_POLICY WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.DeductibleAmount = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo policy allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As EmeaCargoPolicyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo policy approves after the broker amends the slip.
        ''' </summary>
        Public Function FindEmeaCargoPolicyByPeriod(ByVal grossWeightKg As Decimal) As List(Of EmeaCargoPolicyServiceRow)
            Dim result As New List(Of EmeaCargoPolicyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, CARGO_REF, SURVEYOR_REF, SETTLEMENT_DATE, DEDUCTIBLE_AMOUNT FROM dbo.EMEA_CARGO_POLICY WHERE GROSS_WEIGHT_KG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", grossWeightKg)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoPolicyServiceRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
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
