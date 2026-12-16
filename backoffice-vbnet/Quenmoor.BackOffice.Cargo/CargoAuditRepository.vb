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

Namespace Quenmoor.BackOffice.Cargo

    ''' <summary>Cargo audit record as stored by the back office.</summary>
    Public Class CargoAuditRepositoryRow
        Public Property AuditNo As String
        Public Property CargoRef As String
        Public Property LienFlag As Boolean
        Public Property CountryCode As String
        Public Property SettlementDate As Date
        Public Property ReserveAmount As Decimal
        Public Property BrokerRef As String
        Public Property InsuredName As String
        Public Property ApprovedFlag As Boolean
        Public Property VesselName As String
        Public Property EffectiveDate As Date
        Public Property NetAmount As Decimal

    End Class

    ''' <summary>
    ''' Cargo audit re-rates for the monthly bordereau.
    ''' </summary>
    Public Class CargoAuditRepository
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
        ''' Cargo audit posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateAuditNo(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.AuditNo) Then
                problems.Add("Audit no is required")
            ElseIf rec.AuditNo.Length > 12 Then
                problems.Add("Audit no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit validates for the nightly close.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 12 Then
                problems.Add("Cargo ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit reverses for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2009, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit reconciles for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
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
        ''' Cargo audit allocates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit archives when the vessel changes flag.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Cargo audit reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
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
        ''' Cargo audit recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As CargoAuditRepositoryRow) As List(Of String)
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
        ''' Cargo audit screens for sanction screening.
        ''' </summary>
        Public Function CalculateShare(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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
        ''' Cargo audit flags after the broker amends the slip.
        ''' </summary>
        Public Function FindCargoAuditByBroker(ByVal countryCode As String) As List(Of CargoAuditRepositoryRow)
            Dim result As New List(Of CargoAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, SETTLEMENT_DATE FROM dbo.CARGO_AUDIT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo audit screens for the monthly bordereau.
        ''' </summary>
        Public Function FindCargoAuditOpen(ByVal vesselName As String) As List(Of CargoAuditRepositoryRow)
            Dim result As New List(Of CargoAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, SETTLEMENT_DATE FROM dbo.CARGO_AUDIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo audit enriches after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo audit re-rates for the claims handler queue.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Cargo audit allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindCargoAuditByBroker2(ByVal vesselName As String) As List(Of CargoAuditRepositoryRow)
            Dim result As New List(Of CargoAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, SETTLEMENT_DATE FROM dbo.CARGO_AUDIT WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Cargo audit reverses once the treaty year rolls over.
        ''' </summary>
        Public Function FindCargoAuditByKey(ByVal cargoRef As String) As List(Of CargoAuditRepositoryRow)
            Dim result As New List(Of CargoAuditRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT AUDIT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, SETTLEMENT_DATE FROM dbo.CARGO_AUDIT WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New CargoAuditRepositoryRow()
                            rec.AuditNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.LienFlag = rdr.GetBoolean(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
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
