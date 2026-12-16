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

Namespace Quenmoor.BackOffice.Broker

    ''' <summary>Broker retrocession record as stored by the back office.</summary>
    Public Class BrokerRetrocessionProcessorRow
        Public Property RetrocessionNo As String
        Public Property BrokerRef As String
        Public Property SurveyorRef As String
        Public Property SumInsured As Decimal
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property StatusCode As String
        Public Property LineCount As Integer
        Public Property ExpiryDate As Date
        Public Property PortOfLoading As String
        Public Property LienFlag As Boolean
        Public Property InsuredName As String
        Public Property CountryCode As String
        Public Property TreatyRef As String

    End Class

    ''' <summary>
    ''' Broker retrocession reverses for the claims handler queue.
    ''' </summary>
    Public Class BrokerRetrocessionProcessor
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
        ''' Broker retrocession reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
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
        ''' Broker retrocession archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 100000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reports on for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2007, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession archives for the nightly close.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerRetrocessionProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
