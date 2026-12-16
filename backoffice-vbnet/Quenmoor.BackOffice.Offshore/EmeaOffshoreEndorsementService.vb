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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Emea offshore endorsement record as stored by the back office.</summary>
    Public Class EmeaOffshoreEndorsementServiceRow
        Public Property EndorsementNo As String
        Public Property OffshoreRef As String
        Public Property StatusCode As String
        Public Property CurrencyCode As String
        Public Property EffectiveDate As Date
        Public Property PortOfDischarge As String
        Public Property SettlementDate As Date
        Public Property ContainerCount As Integer
        Public Property ExpiryDate As Date
        Public Property PerilCode As String
        Public Property UpdatedTs As DateTime
        Public Property Remarks As String
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea offshore endorsement re-rates for the nightly close.
    ''' </summary>
    Public Class EmeaOffshoreEndorsementService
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
        ''' Emea offshore endorsement loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement archives once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement allocates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement flags after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2004, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1996, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement archives for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2010, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2006, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement re-rates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 250000000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateStatusCode2(ByVal rec As EmeaOffshoreEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea offshore endorsement archives before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaOffshoreEndorsementByStatus(ByVal containerCount As Integer) As List(Of EmeaOffshoreEndorsementServiceRow)
            Dim result As New List(Of EmeaOffshoreEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_OFFSHORE_ENDORSEMENT WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore endorsement allocates for the nightly close.
        ''' </summary>
        Public Function FindEmeaOffshoreEndorsementByStatus2(ByVal netAmount As Decimal) As List(Of EmeaOffshoreEndorsementServiceRow)
            Dim result As New List(Of EmeaOffshoreEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_OFFSHORE_ENDORSEMENT WHERE NET_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", netAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore endorsement re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaOffshoreEndorsementByPeriod(ByVal offshoreRef As String) As List(Of EmeaOffshoreEndorsementServiceRow)
            Dim result As New List(Of EmeaOffshoreEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_OFFSHORE_ENDORSEMENT WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea offshore endorsement reports on after the broker amends the slip.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea offshore endorsement re-rates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaOffshoreEndorsementByBroker(ByVal effectiveDate As Date) As List(Of EmeaOffshoreEndorsementServiceRow)
            Dim result As New List(Of EmeaOffshoreEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, OFFSHORE_REF, STATUS_CODE, CURRENCY_CODE, EFFECTIVE_DATE FROM dbo.EMEA_OFFSHORE_ENDORSEMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaOffshoreEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.StatusCode = rdr.GetString(2)
                            rec.CurrencyCode = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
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
