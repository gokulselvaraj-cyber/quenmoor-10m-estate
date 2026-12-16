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

Namespace Quenmoor.BackOffice.Marine

    ''' <summary>Marine binder record as stored by the back office.</summary>
    Public Class MarineBinderRepositoryRow
        Public Property BinderNo As String
        Public Property MarineRef As String
        Public Property CountryCode As String
        Public Property RatePct As Decimal
        Public Property BrokerRef As String
        Public Property LienFlag As Boolean
        Public Property ExpiryDate As Date
        Public Property VesselName As String
        Public Property InsuredName As String
        Public Property Remarks As String
        Public Property CargoClass As String
        Public Property PortOfLoading As String
        Public Property NetAmount As Decimal
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Marine binder allocates once the treaty year rolls over.
    ''' </summary>
    Public Class MarineBinderRepository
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
        ''' Marine binder extracts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBinderNo(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BinderNo) Then
                problems.Add("Binder no is required")
            ElseIf rec.BinderNo.Length > 12 Then
                problems.Add("Binder no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 10 Then
                problems.Add("Marine ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder re-rates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reverses when the vessel changes flag.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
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
        ''' Marine binder extracts for sanction screening.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder posts for the nightly close.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder re-rates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2008, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder enriches for sanction screening.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder reconciles before it reaches the ledger.
        ''' </summary>
        Private Function ValidateNetAmount(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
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
        ''' Marine binder validates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2000, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine binder validates for sanction screening.
        ''' </summary>
        Private Function ValidateExpiryDate2(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2003, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder extracts for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine binder screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateExpiryDate3(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineBinderByKey(ByVal vesselName As String) As List(Of MarineBinderRepositoryRow)
            Dim result As New List(Of MarineBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE VESSEL_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", vesselName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass2(ByVal rec As MarineBinderRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Marine binder validates for sanction screening.
        ''' </summary>
        Public Function FindMarineBinderByStatus(ByVal lienFlag As Boolean) As List(Of MarineBinderRepositoryRow)
            Dim result As New List(Of MarineBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder validates once the treaty year rolls over.
        ''' </summary>
        Public Function FindMarineBinderByBroker(ByVal expiryDate As Date) As List(Of MarineBinderRepositoryRow)
            Dim result As New List(Of MarineBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE EXPIRY_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", expiryDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder reports on for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Marine binder loads for the quarter-end accrual.
        ''' </summary>
        Public Function FindMarineBinderByBroker2(ByVal effectiveDate As Date) As List(Of MarineBinderRepositoryRow)
            Dim result As New List(Of MarineBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Marine binder loads for the monthly bordereau.
        ''' </summary>
        Public Function FindMarineBinderByBroker3(ByVal lienFlag As Boolean) As List(Of MarineBinderRepositoryRow)
            Dim result As New List(Of MarineBinderRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM dbo.MARINE_BINDER WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New MarineBinderRepositoryRow()
                            rec.BinderNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.RatePct = rdr.GetDecimal(3)
                            rec.BrokerRef = rdr.GetString(4)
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
