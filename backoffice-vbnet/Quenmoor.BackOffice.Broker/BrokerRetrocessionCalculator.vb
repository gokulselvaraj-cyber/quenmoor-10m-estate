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
    Public Class BrokerRetrocessionCalculatorRow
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
    ''' Broker retrocession extracts so finance can reconcile.
    ''' </summary>
    Public Class BrokerRetrocessionCalculator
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
        ''' Broker retrocession loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRetrocessionNo(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 100000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reports on so finance can reconcile.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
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
        ''' Broker retrocession recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession loads when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession archives for the claims handler queue.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindBrokerRetrocessionByStatus(ByVal insuredName As String) As List(Of BrokerRetrocessionCalculatorRow)
            Dim result As New List(Of BrokerRetrocessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, BROKER_REF, SURVEYOR_REF, SUM_INSURED, CONTACT_EMAIL FROM dbo.BROKER_RETROCESSION WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRetrocessionCalculatorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker retrocession approves for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker retrocession enriches so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker retrocession allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRetrocessionNo2(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RetrocessionNo) Then
                problems.Add("Retrocession no is required")
            ElseIf rec.RetrocessionNo.Length > 12 Then
                problems.Add("Retrocession no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker retrocession reverses after the broker amends the slip.
        ''' </summary>
        Public Function FindBrokerRetrocessionByBroker(ByVal contactEmail As String) As List(Of BrokerRetrocessionCalculatorRow)
            Dim result As New List(Of BrokerRetrocessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, BROKER_REF, SURVEYOR_REF, SUM_INSURED, CONTACT_EMAIL FROM dbo.BROKER_RETROCESSION WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRetrocessionCalculatorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker retrocession enriches for sanction screening.
        ''' </summary>
        Public Function FindBrokerRetrocessionByPeriod(ByVal portOfLoading As String) As List(Of BrokerRetrocessionCalculatorRow)
            Dim result As New List(Of BrokerRetrocessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, BROKER_REF, SURVEYOR_REF, SUM_INSURED, CONTACT_EMAIL FROM dbo.BROKER_RETROCESSION WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRetrocessionCalculatorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker retrocession reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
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
        ''' Broker retrocession allocates for sanction screening.
        ''' </summary>
        Public Function FindBrokerRetrocessionOpen(ByVal retrocessionNo As String) As List(Of BrokerRetrocessionCalculatorRow)
            Dim result As New List(Of BrokerRetrocessionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RETROCESSION_NO, BROKER_REF, SURVEYOR_REF, SUM_INSURED, CONTACT_EMAIL FROM dbo.BROKER_RETROCESSION WHERE RETROCESSION_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", retrocessionNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerRetrocessionCalculatorRow()
                            rec.RetrocessionNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.SumInsured = rdr.GetDecimal(3)
                            rec.ContactEmail = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker retrocession screens for sanction screening.
        ''' </summary>
        Private Function ValidateStatusCode3(ByVal rec As BrokerRetrocessionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
