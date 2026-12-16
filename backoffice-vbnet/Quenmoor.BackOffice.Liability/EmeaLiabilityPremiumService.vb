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

Namespace Quenmoor.BackOffice.Liability

    ''' <summary>Emea liability premium record as stored by the back office.</summary>
    Public Class EmeaLiabilityPremiumServiceRow
        Public Property PremiumNo As String
        Public Property LiabilityRef As String
        Public Property RatePct As Decimal
        Public Property CreatedBy As String
        Public Property EffectiveDate As Date
        Public Property ApprovedFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Emea liability premium recalculates for the quarter-end accrual.
    ''' </summary>
    Public Class EmeaLiabilityPremiumService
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
        ''' Emea liability premium extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePremiumNo(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PremiumNo) Then
                problems.Add("Premium no is required")
            ElseIf rec.PremiumNo.Length > 12 Then
                problems.Add("Premium no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1995, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium reports on for sanction screening.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1993, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium approves for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumByStatus(ByVal currencyCode As String) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability premium loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLiabilityRef2(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 10 Then
                problems.Add("Liability ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct2(ByVal rec As EmeaLiabilityPremiumServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 5000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability premium approves so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumOpen(ByVal effectiveDate As Date) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability premium allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumByKey(ByVal liabilityRef As String) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE LIABILITY_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", liabilityRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability premium posts once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumByStatus2(ByVal ratePct As Decimal) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability premium archives for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumByStatus3(ByVal currencyCode As String) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability premium reports on before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaLiabilityPremiumOpen2(ByVal portOfLoading As String) As List(Of EmeaLiabilityPremiumServiceRow)
            Dim result As New List(Of EmeaLiabilityPremiumServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT PREMIUM_NO, LIABILITY_REF, RATE_PCT, CREATED_BY, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_PREMIUM WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityPremiumServiceRow()
                            rec.PremiumNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CreatedBy = rdr.GetString(3)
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
