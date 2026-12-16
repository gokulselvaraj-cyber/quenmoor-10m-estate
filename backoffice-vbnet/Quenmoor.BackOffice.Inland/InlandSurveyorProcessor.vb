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

    ''' <summary>Inland surveyor record as stored by the back office.</summary>
    Public Class InlandSurveyorProcessorRow
        Public Property SurveyorNo As String
        Public Property InlandRef As String
        Public Property LienFlag As Boolean
        Public Property Quantity As Integer
        Public Property InsuredName As String
        Public Property BrokerRef As String
        Public Property Remarks As String
        Public Property TreatyRef As String
        Public Property CancelledFlag As Boolean

    End Class

    ''' <summary>
    ''' Inland surveyor posts for the nightly close.
    ''' </summary>
    Public Class InlandSurveyorProcessor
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
        ''' Inland surveyor allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorNo(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorNo) Then
                problems.Add("Surveyor no is required")
            ElseIf rec.SurveyorNo.Length > 12 Then
                problems.Add("Surveyor no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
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
        ''' Inland surveyor recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor reports on for the nightly close.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor re-rates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindInlandSurveyorOpen(ByVal cancelledFlag As Boolean) As List(Of InlandSurveyorProcessorRow)
            Dim result As New List(Of InlandSurveyorProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT SURVEYOR_NO, INLAND_REF, LIEN_FLAG, QUANTITY, INSURED_NAME FROM dbo.INLAND_SURVEYOR WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New InlandSurveyorProcessorRow()
                            rec.SurveyorNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.Quantity = rdr.GetInt32(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Inland surveyor reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Inland surveyor approves so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks2(ByVal rec As InlandSurveyorProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
