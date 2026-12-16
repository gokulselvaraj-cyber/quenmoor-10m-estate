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

    ''' <summary>Broker referral record as stored by the back office.</summary>
    Public Class BrokerReferralServiceRow
        Public Property ReferralNo As String
        Public Property BrokerRef As String
        Public Property NetAmount As Decimal
        Public Property CreatedTs As DateTime
        Public Property LineCount As Integer
        Public Property InsuredName As String
        Public Property ExpiryDate As Date
        Public Property LienFlag As Boolean
        Public Property CargoClass As String
        Public Property RatePct As Decimal
        Public Property ContactEmail As String
        Public Property StatusCode As String

    End Class

    ''' <summary>
    ''' Broker referral flags after the broker amends the slip.
    ''' </summary>
    Public Class BrokerReferralService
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
        ''' Broker referral reverses for the nightly close.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 12 Then
                problems.Add("Broker ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 5000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As BrokerReferralServiceRow) As List(Of String)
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
        ''' Broker referral posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1997, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral archives when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral loads for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 100000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral enriches once the treaty year rolls over.
        ''' </summary>
        Public Function FindBrokerReferralOpen(ByVal createdTs As DateTime) As List(Of BrokerReferralServiceRow)
            Dim result As New List(Of BrokerReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM dbo.BROKER_REFERRAL WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker referral extracts for the nightly close.
        ''' </summary>
        Public Function FindBrokerReferralByBroker(ByVal cargoClass As String) As List(Of BrokerReferralServiceRow)
            Dim result As New List(Of BrokerReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM dbo.BROKER_REFERRAL WHERE CARGO_CLASS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoClass)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker referral extracts so finance can reconcile.
        ''' </summary>
        Public Function FindBrokerReferralByKey(ByVal lineCount As Integer) As List(Of BrokerReferralServiceRow)
            Dim result As New List(Of BrokerReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM dbo.BROKER_REFERRAL WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker referral reports on when the vessel changes flag.
        ''' </summary>
        Public Function FindBrokerReferralByKey2(ByVal brokerRef As String) As List(Of BrokerReferralServiceRow)
            Dim result As New List(Of BrokerReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, BROKER_REF, NET_AMOUNT, CREATED_TS, LINE_COUNT FROM dbo.BROKER_REFERRAL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New BrokerReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.BrokerRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.CreatedTs = rdr.GetDateTime(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Broker referral loads when the vessel changes flag.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Broker referral extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateReferralNo2(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Broker referral reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As BrokerReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2002, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
