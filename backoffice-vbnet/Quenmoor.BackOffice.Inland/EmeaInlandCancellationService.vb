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

    ''' <summary>Emea inland cancellation record as stored by the back office.</summary>
    Public Class EmeaInlandCancellationServiceRow
        Public Property CancellationNo As String
        Public Property InlandRef As String
        Public Property NetAmount As Decimal
        Public Property RatePct As Decimal
        Public Property UpdatedTs As DateTime
        Public Property LienFlag As Boolean
        Public Property SettlementDate As Date
        Public Property LineCount As Integer
        Public Property SumInsured As Decimal
        Public Property CreatedTs As DateTime
        Public Property Remarks As String
        Public Property PerilCode As String
        Public Property Priority As Integer
        Public Property InsuredName As String

    End Class

    ''' <summary>
    ''' Emea inland cancellation flags after the broker amends the slip.
    ''' </summary>
    Public Class EmeaInlandCancellationService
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
        ''' Emea inland cancellation archives for the nightly close.
        ''' </summary>
        Private Function ValidateCancellationNo(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CancellationNo) Then
                problems.Add("Cancellation no is required")
            ElseIf rec.CancellationNo.Length > 12 Then
                problems.Add("Cancellation no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateInlandRef(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InlandRef) Then
                problems.Add("Inland ref is required")
            ElseIf rec.InlandRef.Length > 12 Then
                problems.Add("Inland ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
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
        ''' Emea inland cancellation extracts when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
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
        ''' Emea inland cancellation loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1998, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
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
        ''' Emea inland cancellation allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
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
        ''' Emea inland cancellation flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation reverses for the nightly close.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation recalculates so finance can reconcile.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation re-rates before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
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
        ''' Emea inland cancellation archives ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation archives after the broker amends the slip.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland cancellation screens so finance can reconcile.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland cancellation extracts after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland cancellation reverses when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount2(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea inland cancellation extracts for the nightly close.
        ''' </summary>
        Public Function FindEmeaInlandCancellationByKey(ByVal updatedTs As DateTime) As List(Of EmeaInlandCancellationServiceRow)
            Dim result As New List(Of EmeaInlandCancellationServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CANCELLATION_NO, INLAND_REF, NET_AMOUNT, RATE_PCT, UPDATED_TS FROM dbo.EMEA_INLAND_CANCELLATION WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaInlandCancellationServiceRow()
                            rec.CancellationNo = rdr.GetString(0)
                            rec.InlandRef = rdr.GetString(1)
                            rec.NetAmount = rdr.GetDecimal(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea inland cancellation loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCreatedTs2(ByVal rec As EmeaInlandCancellationServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2001, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea inland cancellation enriches before it reaches the ledger.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
