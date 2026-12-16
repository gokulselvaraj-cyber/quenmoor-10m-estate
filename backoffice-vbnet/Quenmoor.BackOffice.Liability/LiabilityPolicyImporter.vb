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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Liability policy record as stored by the back office.</summary>
    Public Class LiabilityPolicyImporterRow
        Public Property PolicyNo As String
        Public Property LiabilityRef As String
        Public Property DeductibleAmount As Decimal
        Public Property SurveyorRef As String
        Public Property CurrencyCode As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property VoyageRef As String
        Public Property LineCount As Integer
        Public Property CreatedTs As DateTime
        Public Property PortOfLoading As String

    End Class

    ''' <summary>
    ''' Liability policy recalculates for sanction screening.
    ''' </summary>
    Public Class LiabilityPolicyImporter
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
        ''' Liability policy enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 5000000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1992, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy re-rates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy screens before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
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
        ''' Liability policy enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability policy posts for sanction screening.
        ''' </summary>
        Public Function FindLiabilityPolicyByStatus(ByVal lineCount As Integer) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy recalculates so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability policy enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy archives before it reaches the ledger.
        ''' </summary>
        Public Function FindLiabilityPolicyByStatus2(ByVal lineCount As Integer) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateApprovedFlag3(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy re-rates for the quarter-end accrual.
        ''' </summary>
        Public Function FindLiabilityPolicyByStatus3(ByVal liabilityRef As String) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy reconciles for the claims handler queue.
        ''' </summary>
        Public Function FindLiabilityPolicyByBroker(ByVal policyNo As String) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As LiabilityPolicyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability policy enriches for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability policy extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindLiabilityPolicyByKey(ByVal portOfLoading As String) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy loads for the nightly close.
        ''' </summary>
        Public Function FindLiabilityPolicyOpen(ByVal voyageRef As String) As List(Of LiabilityPolicyImporterRow)
            Dim result As New List(Of LiabilityPolicyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SURVEYOR_REF, CURRENCY_CODE FROM dbo.LIABILITY_POLICY WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityPolicyImporterRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.DeductibleAmount = rdr.GetDecimal(2)
                            rec.SurveyorRef = rdr.GetString(3)
                            rec.CurrencyCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability policy loads for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
