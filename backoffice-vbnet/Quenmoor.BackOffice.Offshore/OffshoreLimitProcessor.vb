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

    ''' <summary>Offshore limit record as stored by the back office.</summary>
    Public Class OffshoreLimitProcessorRow
        Public Property LimitNo As String
        Public Property OffshoreRef As String
        Public Property EffectiveDate As Date
        Public Property CountryCode As String
        Public Property ApprovedFlag As Boolean
        Public Property ReserveAmount As Decimal
        Public Property UpdatedTs As DateTime
        Public Property ContactEmail As String
        Public Property PerilCode As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore limit validates when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreLimitProcessor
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
        ''' Offshore limit allocates for the nightly close.
        ''' </summary>
        Private Function ValidateLimitNo(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LimitNo) Then
                problems.Add("Limit no is required")
            ElseIf rec.LimitNo.Length > 12 Then
                problems.Add("Limit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 12 Then
                problems.Add("Offshore ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1997, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit reconciles for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit recalculates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit screens for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit reports on for sanction screening.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit posts for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore limit loads when the surveyor report arrives.
        ''' </summary>
        Public Function FindOffshoreLimitByStatus(ByVal contactEmail As String) As List(Of OffshoreLimitProcessorRow)
            Dim result As New List(Of OffshoreLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM dbo.OFFSHORE_LIMIT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore limit extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As OffshoreLimitProcessorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore limit screens for sanction screening.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore limit flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateCommission2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore limit archives when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreLimitOpen(ByVal limitNo As String) As List(Of OffshoreLimitProcessorRow)
            Dim result As New List(Of OffshoreLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM dbo.OFFSHORE_LIMIT WHERE LIMIT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", limitNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore limit extracts for the nightly close.
        ''' </summary>
        Public Function FindOffshoreLimitOpen2(ByVal countryCode As String) As List(Of OffshoreLimitProcessorRow)
            Dim result As New List(Of OffshoreLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM dbo.OFFSHORE_LIMIT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore limit validates ahead of the audit cut-off.
        ''' </summary>
        Public Function FindOffshoreLimitByBroker(ByVal settlementDate As Date) As List(Of OffshoreLimitProcessorRow)
            Dim result As New List(Of OffshoreLimitProcessorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LIMIT_NO, OFFSHORE_REF, EFFECTIVE_DATE, COUNTRY_CODE, APPROVED_FLAG FROM dbo.OFFSHORE_LIMIT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreLimitProcessorRow()
                            rec.LimitNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
