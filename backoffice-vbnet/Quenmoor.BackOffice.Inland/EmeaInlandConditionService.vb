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

    ''' <summary>Emea inland condition record as stored by the back office.</summary>
    Public Class EmeaInlandConditionServiceRow
        Public Property ConditionNo As String
        Public Property InlandRef As String
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property InsuredName As String
        Public Property NetAmount As Decimal
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property ApprovedFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea inland condition posts when the vessel changes flag.
    ''' </summary>
    Public Class EmeaInlandConditionService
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
        ''' Emea inland condition flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateConditionNo(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ConditionNo) Then
                problems.Add("Condition no is required")
            ElseIf rec.ConditionNo.Length > 12 Then
                problems.Add("Condition no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 16 Then
                problems.Add("Inland ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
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
        ''' Emea inland condition reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1996, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition reverses for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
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
        ''' Emea inland condition approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition validates once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland condition allocates for sanction screening.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaInlandConditionServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland condition posts when the surveyor report arrives.
        ''' </summary>
        Public Function FindEmeaInlandConditionOpen(ByVal expiryDate As Date) As List(Of EmeaInlandConditionServiceRow)
            Dim result As New List(Of EmeaInlandConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, LIEN_FLAG, SETTLEMENT_DATE, INSURED_NAME FROM dbo.EMEA_INLAND_CONDITION WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland condition reverses for sanction screening.
        ''' </summary>
        Public Function FindEmeaInlandConditionByStatus(ByVal settlementDate As Date) As List(Of EmeaInlandConditionServiceRow)
            Dim result As New List(Of EmeaInlandConditionServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONDITION_NO, INLAND_REF, LIEN_FLAG, SETTLEMENT_DATE, INSURED_NAME FROM dbo.EMEA_INLAND_CONDITION WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandConditionServiceRow()
                            rec.ConditionNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.SettlementDate = rdr.GetDateTime(3)
                            rec.InsuredName = rdr.GetString(4)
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
