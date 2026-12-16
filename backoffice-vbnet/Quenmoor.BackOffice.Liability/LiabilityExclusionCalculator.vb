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

    ''' <summary>Liability exclusion record as stored by the back office.</summary>
    Public Class LiabilityExclusionCalculatorRow
        Public Property ExclusionNo As String
        Public Property LiabilityRef As String
        Public Property RatePct As Decimal
        Public Property CancelledFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property ExpiryDate As Date
        Public Property LineCount As Integer
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property ReserveAmount As Decimal
        Public Property CountryCode As String

    End Class

    ''' <summary>
    ''' Liability exclusion recalculates before it reaches the ledger.
    ''' </summary>
    Public Class LiabilityExclusionCalculator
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
        ''' Liability exclusion approves for the claims handler queue.
        ''' </summary>
        Private Function ValidateExclusionNo(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ExclusionNo) Then
                problems.Add("Exclusion no is required")
            ElseIf rec.ExclusionNo.Length > 12 Then
                problems.Add("Exclusion no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 12 Then
                problems.Add("Liability ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion enriches ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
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
        ''' Liability exclusion loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1996, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion reverses for the nightly close.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2002, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion posts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2004, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion reverses for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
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
        ''' Liability exclusion enriches once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion enriches so finance can reconcile.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 100000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion reconciles after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion archives for sanction screening.
        ''' </summary>
        Private Function ValidateUpdatedTs2(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion extracts for the nightly close.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As LiabilityExclusionCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1998, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability exclusion enriches after the broker amends the slip.
        ''' </summary>
        Public Function FindLiabilityExclusionByPeriod(ByVal countryCode As String) As List(Of LiabilityExclusionCalculatorRow)
            Dim result As New List(Of LiabilityExclusionCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT EXCLUSION_NO, LIABILITY_REF, RATE_PCT, CANCELLED_FLAG, UPDATED_TS FROM dbo.LIABILITY_EXCLUSION WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityExclusionCalculatorRow()
                            rec.ExclusionNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.RatePct = rdr.GetDecimal(2)
                            rec.CancelledFlag = rdr.GetBoolean(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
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
