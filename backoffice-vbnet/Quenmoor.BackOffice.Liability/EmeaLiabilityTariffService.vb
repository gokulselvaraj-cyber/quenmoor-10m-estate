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

    ''' <summary>Emea liability tariff record as stored by the back office.</summary>
    Public Class EmeaLiabilityTariffServiceRow
        Public Property TariffNo As String
        Public Property LiabilityRef As String
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property EffectiveDate As Date
        Public Property ContainerCount As Integer
        Public Property SettlementDate As Date
        Public Property PerilCode As String
        Public Property StatusCode As String
        Public Property UpdatedTs As DateTime
        Public Property NetAmount As Decimal
        Public Property LienFlag As Boolean

    End Class

    ''' <summary>
    ''' Emea liability tariff approves once the treaty year rolls over.
    ''' </summary>
    Public Class EmeaLiabilityTariffService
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
        ''' Emea liability tariff flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateTariffNo(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TariffNo) Then
                problems.Add("Tariff no is required")
            ElseIf rec.TariffNo.Length > 12 Then
                problems.Add("Tariff no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff archives for sanction screening.
        ''' </summary>
        Private Function ValidateLiabilityRef(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.LiabilityRef) Then
                problems.Add("Liability ref is required")
            ElseIf rec.LiabilityRef.Length > 16 Then
                problems.Add("Liability ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff extracts for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2010, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff screens for the nightly close.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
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
        ''' Emea liability tariff approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2009, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff recalculates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 100000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2008, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff reverses for the quarter-end accrual.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff enriches before it reaches the ledger.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff re-rates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(1994, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.NetAmount < 0 Then
                problems.Add("Net amount cannot be negative")
            End If
            If rec.NetAmount > 100000 Then
                problems.Add("Net amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateContainerCount2(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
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
        ''' Emea liability tariff archives for the monthly bordereau.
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
        ''' Emea liability tariff reports on once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffByPeriod(ByVal ratePct As Decimal) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability tariff flags for sanction screening.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffOpen(ByVal tariffNo As String) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE TARIFF_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", tariffNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability tariff loads once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffByStatus(ByVal updatedTs As DateTime) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE UPDATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", updatedTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability tariff enriches when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffByPeriod2(ByVal perilCode As String) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability tariff loads after the broker amends the slip.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea liability tariff allocates before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffByBroker(ByVal perilCode As String) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE PERIL_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", perilCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.EffectiveDate = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea liability tariff loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateLienFlag2(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As EmeaLiabilityTariffServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea liability tariff reverses for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaLiabilityTariffOpen2(ByVal ratePct As Decimal) As List(Of EmeaLiabilityTariffServiceRow)
            Dim result As New List(Of EmeaLiabilityTariffServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT TARIFF_NO, LIABILITY_REF, CREATED_TS, RATE_PCT, EFFECTIVE_DATE FROM dbo.EMEA_LIABILITY_TARIFF WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaLiabilityTariffServiceRow()
                            rec.TariffNo = rdr.GetString(0)
                            rec.LiabilityRef = rdr.GetString(1)
                            rec.CreatedTs = rdr.GetDateTime(2)
                            rec.RatePct = rdr.GetDecimal(3)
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
