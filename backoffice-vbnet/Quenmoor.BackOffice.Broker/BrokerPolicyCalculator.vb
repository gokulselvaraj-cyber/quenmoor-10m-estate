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

    ''' <summary>Broker policy record as stored by the back office.</summary>
    Public Class BrokerPolicyCalculatorRow
        Public Property PolicyNo As String
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property CreatedBy As String
        Public Property ExpiryDate As Date
        Public Property SumInsured As Decimal
        Public Property NetAmount As Decimal
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property Quantity As Integer
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property LineCount As Integer
        Public Property CargoClass As String

    End Class

    ''' <summary>
    ''' Broker policy flags after the broker amends the slip.
    ''' </summary>
    Public Class BrokerPolicyCalculator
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
        ''' Broker policy enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePolicyNo(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PolicyNo) Then
                problems.Add("Policy no is required")
            ElseIf rec.PolicyNo.Length > 12 Then
                problems.Add("Policy no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 16 Then
                problems.Add("Broker ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy reports on when the vessel changes flag.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1990, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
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
        ''' Broker policy reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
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
        ''' Broker policy re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy posts for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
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
        ''' Broker policy approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerPolicyCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker policy reports on before it reaches the ledger.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker policy screens before it reaches the ledger.
        ''' </summary>
        Public Function FindBrokerPolicyOpen(ByVal quantity As Integer) As List(Of BrokerPolicyCalculatorRow)
            Dim result As New List(Of BrokerPolicyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM dbo.BROKER_POLICY WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPolicyCalculatorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker policy archives for the monthly bordereau.
        ''' </summary>
        Public Function FindBrokerPolicyByPeriod(ByVal statusCode As String) As List(Of BrokerPolicyCalculatorRow)
            Dim result As New List(Of BrokerPolicyCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT POLICY_NO, BROKER_REF, STATUS_CODE, CREATED_BY, EXPIRY_DATE FROM dbo.BROKER_POLICY WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerPolicyCalculatorRow()
                            rec.PolicyNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
