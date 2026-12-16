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

Namespace Quenmoor.BackOffice.Inland

    ''' <summary>Inland policy record as stored by the back office.</summary>
    Public Class InlandPolicyProcessorRow
        Public Property PolicyNo As String
        Public Property InlandRef As String
        Public Property PerilCode As String
        Public Property TreatyRef As String
        Public Property CreatedBy As String
        Public Property SurveyorRef As String
        Public Property Quantity As Integer
        Public Property DeductibleAmount As Decimal
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Inland policy re-rates for sanction screening.
    ''' </summary>
    Public Class InlandPolicyProcessor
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
        ''' Inland policy reverses for sanction screening.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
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
        ''' Inland policy validates for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode2(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy re-rates so finance can reconcile.
        ''' </summary>
        Public Function FindInlandPolicyByPeriod(ByVal policyNo As String) As List(Of InlandPolicyProcessorRow)
            Dim result As New List(Of InlandPolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE POLICY_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", policyNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyProcessorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland policy flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePolicyNo2(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy screens ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandPolicyByBroker(ByVal deductibleAmount As Decimal) As List(Of InlandPolicyProcessorRow)
            Dim result As New List(Of InlandPolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyProcessorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland policy approves for the nightly close.
        ''' </summary>
        Public Function FindInlandPolicyByKey(ByVal cargoClass As String) As List(Of InlandPolicyProcessorRow)
            Dim result As New List(Of InlandPolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyProcessorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland policy recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedBy2(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy posts for the monthly bordereau.
        ''' </summary>
        Public Function FindInlandPolicyByBroker2(ByVal deductibleAmount As Decimal) As List(Of InlandPolicyProcessorRow)
            Dim result As New List(Of InlandPolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyProcessorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland policy allocates after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Inland policy screens for the claims handler queue.
        ''' </summary>
        Public Function FindInlandPolicyOpen(ByVal cargoClass As String) As List(Of InlandPolicyProcessorRow)
            Dim result As New List(Of InlandPolicyProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyProcessorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.PerilCode = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.CreatedBy = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland policy allocates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode3(ByVal rec As InlandPolicyProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy enriches for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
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
