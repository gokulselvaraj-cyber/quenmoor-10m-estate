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

    ''' <summary>Liability audit record as stored by the back office.</summary>
    Public Class LiabilityAuditCalculatorRow
        Public Property AuditNo As String
        Public Property LiabilityRef As String
        Public Property CargoClass As String
        Public Property TreatyRef As String
        Public Property ExpiryDate As Date
        Public Property CountryCode As String
        Public Property SettlementDate As Date
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Liability audit approves for the nightly close.
    ''' </summary>
    Public Class LiabilityAuditCalculator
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
        ''' Liability audit recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit enriches for the nightly close.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit recalculates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2000, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit re-rates for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2007, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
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
        ''' Liability audit reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Liability audit archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As LiabilityAuditCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Liability audit archives ahead of the audit cut-off.
        ''' </summary>
        Public Function FindLiabilityAuditOpen(ByVal settlementDate As Date) As List(Of LiabilityAuditCalculatorRow)
            Dim result As New List(Of LiabilityAuditCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM dbo.LIABILITY_AUDIT WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAuditCalculatorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Liability audit validates when the surveyor report arrives.
        ''' </summary>
        Public Function FindLiabilityAuditByStatus(ByVal contactEmail As String) As List(Of LiabilityAuditCalculatorRow)
            Dim result As New List(Of LiabilityAuditCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, LIABILITY_REF, CARGO_CLASS, TREATY_REF, EXPIRY_DATE FROM dbo.LIABILITY_AUDIT WHERE CONTACT_EMAIL = @p", conn)
                    cmd.Parameters.AddWithValue("@p", contactEmail)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New LiabilityAuditCalculatorRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CargoClass = rdr.GetString(2)
                            rec.TreatyRef = rdr.GetString(3)
                            rec.ExpiryDate = rdr.GetDateTime(4)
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
