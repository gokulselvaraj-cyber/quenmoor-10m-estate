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
    Public Class InlandPolicyCalculatorRow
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
    ''' Inland policy flags for the monthly bordereau.
    ''' </summary>
    Public Class InlandPolicyCalculator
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
        ''' Inland policy reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 10 Then
                problems.Add("Inland ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy enriches for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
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
        ''' Inland policy archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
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
        ''' Inland policy validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As InlandPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland policy approves so finance can reconcile.
        ''' </summary>
        Public Function FindInlandPolicyByKey(ByVal quantity As Integer) As List(Of InlandPolicyCalculatorRow)
            Dim result As New List(Of InlandPolicyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, INLAND_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM dbo.INLAND_POLICY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandPolicyCalculatorRow()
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
