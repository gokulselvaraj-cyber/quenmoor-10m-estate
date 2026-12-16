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

    ''' <summary>Emea transit container record as stored by the back office.</summary>
    Public Class EmeaTransitContainerServiceRow
        Public Property ContainerNo As String
        Public Property TransitRef As String
        Public Property EffectiveDate As Date
        Public Property PortOfLoading As String
        Public Property Priority As Integer
        Public Property ContactEmail As String
        Public Property SettlementDate As Date
        Public Property PortOfDischarge As String
        Public Property TreatyRef As String
        Public Property CurrencyCode As String
        Public Property ExpiryDate As Date
        Public Property RatePct As Decimal
        Public Property NetAmount As Decimal
        Public Property ContainerCount As Integer

    End Class

    ''' <summary>
    ''' Emea transit container reverses before it reaches the ledger.
    ''' </summary>
    Public Class EmeaTransitContainerService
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
        ''' Emea transit container reverses ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateContainerNo(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContainerNo) Then
                problems.Add("Container no is required")
            ElseIf rec.ContainerNo.Length > 12 Then
                problems.Add("Container no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 12 Then
                problems.Add("Transit ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2006, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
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
        ''' Emea transit container reports on before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container allocates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1999, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container validates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container approves ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1991, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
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
        ''' Emea transit container screens when the vessel changes flag.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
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
        ''' Emea transit container validates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaTransitContainerServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 250000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit container approves ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit container recalculates for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitContainerByKey(ByVal priority As Integer) As List(Of EmeaTransitContainerServiceRow)
            Dim result As New List(Of EmeaTransitContainerServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CONTAINER_NO, TRANSIT_REF, EFFECTIVE_DATE, PORT_OF_LOADING, PRIORITY FROM dbo.EMEA_TRANSIT_CONTAINER WHERE PRIORITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", priority)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitContainerServiceRow()
                            rec.ContainerNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.EffectiveDate = rdr.GetDateTime(2)
                            rec.PortOfLoading = rdr.GetString(3)
                            rec.Priority = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit container flags for the monthly bordereau.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
