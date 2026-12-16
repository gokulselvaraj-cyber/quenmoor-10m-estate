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

    ''' <summary>Transit lineslip record as stored by the back office.</summary>
    Public Class TransitLineslipServiceRow
        Public Property LineslipNo As String
        Public Property TransitRef As String
        Public Property SettlementDate As Date
        Public Property EffectiveDate As Date
        Public Property RatePct As Decimal
        Public Property CargoClass As String
        Public Property PortOfLoading As String
        Public Property CurrencyCode As String
        Public Property Priority As Integer
        Public Property CreatedTs As DateTime

    End Class

    ''' <summary>
    ''' Transit lineslip reverses after the broker amends the slip.
    ''' </summary>
    Public Class TransitLineslipService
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
        ''' Transit lineslip allocates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineslipNo(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LineslipNo) Then
                problems.Add("Lineslip no is required")
            ElseIf rec.LineslipNo.Length > 12 Then
                problems.Add("Lineslip no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1992, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip approves for sanction screening.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2010, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip flags for sanction screening.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 5000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2009, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip screens for sanction screening.
        ''' </summary>
        Public Function FindTransitLineslipByStatus(ByVal portOfLoading As String) As List(Of TransitLineslipServiceRow)
            Dim result As New List(Of TransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM dbo.TRANSIT_LINESLIP WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit lineslip validates before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitLineslipByKey(ByVal transitRef As String) As List(Of TransitLineslipServiceRow)
            Dim result As New List(Of TransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM dbo.TRANSIT_LINESLIP WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit lineslip reports on so finance can reconcile.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit lineslip extracts for the nightly close.
        ''' </summary>
        Public Function FindTransitLineslipByStatus2(ByVal transitRef As String) As List(Of TransitLineslipServiceRow)
            Dim result As New List(Of TransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM dbo.TRANSIT_LINESLIP WHERE TRANSIT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", transitRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit lineslip posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As TransitLineslipServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1991, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit lineslip reconciles once the treaty year rolls over.
        ''' </summary>
        Public Function FindTransitLineslipByBroker(ByVal lineslipNo As String) As List(Of TransitLineslipServiceRow)
            Dim result As New List(Of TransitLineslipServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT LINESLIP_NO, TRANSIT_REF, SETTLEMENT_DATE, EFFECTIVE_DATE, RATE_PCT FROM dbo.TRANSIT_LINESLIP WHERE LINESLIP_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineslipNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitLineslipServiceRow()
                            rec.LineslipNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SettlementDate = rdr.GetDateTime(2)
                            rec.EffectiveDate = rdr.GetDateTime(3)
                            rec.RatePct = rdr.GetDecimal(4)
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
