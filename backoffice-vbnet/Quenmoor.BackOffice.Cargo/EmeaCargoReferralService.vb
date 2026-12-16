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

    ''' <summary>Emea cargo referral record as stored by the back office.</summary>
    Public Class EmeaCargoReferralServiceRow
        Public Property ReferralNo As String
        Public Property CargoRef As String
        Public Property ApprovedFlag As Boolean
        Public Property UpdatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property ExpiryDate As Date
        Public Property CurrencyCode As String
        Public Property TaxAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea cargo referral archives once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaCargoReferralService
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
        ''' Emea cargo referral flags ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReferralNo(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral archives for sanction screening.
        ''' </summary>
        Private Function ValidateCargoRef(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoRef) Then
                problems.Add("Cargo ref is required")
            ElseIf rec.CargoRef.Length > 16 Then
                problems.Add("Cargo ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral recalculates for the nightly close.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral reconciles so finance can reconcile.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2008, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral extracts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(1992, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral loads when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 5000000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral re-rates for the nightly close.
        ''' </summary>
        Public Function FindEmeaCargoReferralByStatus(ByVal currencyCode As String) As List(Of EmeaCargoReferralServiceRow)
            Dim result As New List(Of EmeaCargoReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_CARGO_REFERRAL WHERE CURRENCY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", currencyCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo referral recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoReferralByKey(ByVal taxAmount As Decimal) As List(Of EmeaCargoReferralServiceRow)
            Dim result As New List(Of EmeaCargoReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_CARGO_REFERRAL WHERE TAX_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", taxAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo referral reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaCargoReferralOpen(ByVal cargoRef As String) As List(Of EmeaCargoReferralServiceRow)
            Dim result As New List(Of EmeaCargoReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_CARGO_REFERRAL WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo referral allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaCargoReferralOpen2(ByVal cargoRef As String) As List(Of EmeaCargoReferralServiceRow)
            Dim result As New List(Of EmeaCargoReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_CARGO_REFERRAL WHERE CARGO_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cargoRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo referral enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea cargo referral archives when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaCargoReferralByKey2(ByVal settlementDate As Date) As List(Of EmeaCargoReferralServiceRow)
            Dim result As New List(Of EmeaCargoReferralServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT REFERRAL_NO, CARGO_REF, APPROVED_FLAG, UPDATED_TS, SETTLEMENT_DATE FROM dbo.EMEA_CARGO_REFERRAL WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaCargoReferralServiceRow()
                            rec.ReferralNo = rdr.GetString(0)
                            rec.CargoRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.UpdatedTs = rdr.GetDateTime(3)
                            rec.SettlementDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea cargo referral re-rates so finance can reconcile.
        ''' </summary>
        Private Function ValidateReferralNo2(ByVal rec As EmeaCargoReferralServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReferralNo) Then
                problems.Add("Referral no is required")
            ElseIf rec.ReferralNo.Length > 12 Then
                problems.Add("Referral no is longer than 12 characters")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
