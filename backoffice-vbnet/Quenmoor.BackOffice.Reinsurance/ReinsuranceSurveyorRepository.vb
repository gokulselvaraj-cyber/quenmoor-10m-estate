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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Reinsurance surveyor record as stored by the back office.</summary>
    Public Class ReinsuranceSurveyorRepositoryRow
        Public Property SurveyorNo As String
        Public Property ReinsuranceRef As String
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property DeductibleAmount As Decimal
        Public Property NetAmount As Decimal
        Public Property StatusCode As String
        Public Property InsuredName As String
        Public Property GrossAmount As Decimal

    End Class

    ''' <summary>
    ''' Reinsurance surveyor reports on when the vessel changes flag.
    ''' </summary>
    Public Class ReinsuranceSurveyorRepository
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
        ''' Reinsurance surveyor screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 16 Then
                problems.Add("Reinsurance ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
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
        ''' Reinsurance surveyor archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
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
        ''' Reinsurance surveyor archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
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
        ''' Reinsurance surveyor recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor loads so finance can reconcile.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As ReinsuranceSurveyorRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 250000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Reinsurance surveyor allocates when the surveyor report arrives.
        ''' </summary>
        Public Function FindReinsuranceSurveyorByPeriod(ByVal deductibleAmount As Decimal) As List(Of ReinsuranceSurveyorRepositoryRow)
            Dim result As New List(Of ReinsuranceSurveyorRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, REINSURANCE_REF, PORT_OF_LOADING, PRIORITY, DEDUCTIBLE_AMOUNT FROM dbo.REINSURANCE_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ReinsuranceSurveyorRepositoryRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.PortOfLoading = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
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
