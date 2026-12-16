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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Transit referral record as stored by the back office.</summary>
    Public Class TransitReferralServiceRow
        Public Property ReferralNo As String
        Public Property TransitRef As String
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property LineCount As Integer
        Public Property SettlementDate As Date
        Public Property CurrencyCode As String
        Public Property LienFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property ApprovedFlag As Boolean
        Public Property CargoClass As String
        Public Property VoyageRef As String
        Public Property Priority As Integer
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Transit referral extracts once the treaty year rolls over.
    ''' </summary>
    Public Class TransitReferralService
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
        ''' Transit referral reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral re-rates for the claims handler queue.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitReferralServiceRow) As List(Of String)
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
        ''' Transit referral extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral recalculates for sanction screening.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral reports on for sanction screening.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitReferralServiceRow) As List(Of String)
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
        ''' Transit referral reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral allocates when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit referral archives for sanction screening.
        ''' </summary>
        Public Function FindTransitReferralByKey(ByVal brokerRef As String) As List(Of TransitReferralServiceRow)
            Dim result As New List(Of TransitReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM dbo.TRANSIT_REFERRAL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit referral screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As TransitReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit referral reverses so finance can reconcile.
        ''' </summary>
        Public Function FindTransitReferralByPeriod(ByVal priority As Integer) As List(Of TransitReferralServiceRow)
            Dim result As New List(Of TransitReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM dbo.TRANSIT_REFERRAL WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit referral recalculates once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitReferralByKey2(ByVal currencyCode As String) As List(Of TransitReferralServiceRow)
            Dim result As New List(Of TransitReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, TRANSIT_REF, BROKER_REF, INSURED_NAME, LINE_COUNT FROM dbo.TRANSIT_REFERRAL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.BrokerRef = rdr.GetString(2)
                            rec.InsuredName = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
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
