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

Namespace Quenmoor.BackOffice.Reinsurance

    ''' <summary>Emea reinsurance endorsement record as stored by the back office.</summary>
    Public Class EmeaReinsuranceEndorsementServiceRow
        Public Property EndorsementNo As String
        Public Property ReinsuranceRef As String
        Public Property CountryCode As String
        Public Property CargoClass As String
        Public Property CancelledFlag As Boolean
        Public Property ContactEmail As String
        Public Property LineCount As Integer
        Public Property CurrencyCode As String
        Public Property BrokerRef As String
        Public Property StatusCode As String
        Public Property SumInsured As Decimal
        Public Property ContainerCount As Integer
        Public Property EffectiveDate As Date

    End Class

    ''' <summary>
    ''' Emea reinsurance endorsement re-rates before it reaches the ledger.
    ''' </summary>
    Public Class EmeaReinsuranceEndorsementService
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
        ''' Emea reinsurance endorsement recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEndorsementNo(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.EndorsementNo) Then
                problems.Add("Endorsement no is required")
            ElseIf rec.EndorsementNo.Length > 12 Then
                problems.Add("Endorsement no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReinsuranceRef(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReinsuranceRef) Then
                problems.Add("Reinsurance ref is required")
            ElseIf rec.ReinsuranceRef.Length > 12 Then
                problems.Add("Reinsurance ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement loads for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCargoClass(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CargoClass) Then
                problems.Add("Cargo class is required")
            ElseIf rec.CargoClass.Length > 4 Then
                problems.Add("Cargo class is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement screens for sanction screening.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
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
        ''' Emea reinsurance endorsement reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement reports on ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement flags for the nightly close.
        ''' </summary>
        Private Function ValidateStatusCode(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.StatusCode) Then
                problems.Add("Status code is required")
            ElseIf rec.StatusCode.Length > 3 Then
                problems.Add("Status code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement reverses once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateSumInsured(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SumInsured < 0 Then
                problems.Add("Sum insured cannot be negative")
            End If
            If rec.SumInsured > 5000000 Then
                problems.Add("Sum insured exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement reports on for sanction screening.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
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
        ''' Emea reinsurance endorsement screens for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(2001, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement screens for the claims handler queue.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement allocates ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 5D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement loads so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaReinsuranceEndorsementByBroker(ByVal countryCode As String) As List(Of EmeaReinsuranceEndorsementServiceRow)
            Dim result As New List(Of EmeaReinsuranceEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, COUNTRY_CODE, CARGO_CLASS, CANCELLED_FLAG FROM dbo.EMEA_REINSURANCE_ENDORSEMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement recalculates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaReinsuranceEndorsementByKey(ByVal countryCode As String) As List(Of EmeaReinsuranceEndorsementServiceRow)
            Dim result As New List(Of EmeaReinsuranceEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, COUNTRY_CODE, CARGO_CLASS, CANCELLED_FLAG FROM dbo.EMEA_REINSURANCE_ENDORSEMENT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement reverses when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement approves for sanction screening.
        ''' </summary>
        Public Function FindEmeaReinsuranceEndorsementByStatus(ByVal effectiveDate As Date) As List(Of EmeaReinsuranceEndorsementServiceRow)
            Dim result As New List(Of EmeaReinsuranceEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, COUNTRY_CODE, CARGO_CLASS, CANCELLED_FLAG FROM dbo.EMEA_REINSURANCE_ENDORSEMENT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement extracts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCancelledFlag2(ByVal rec As EmeaReinsuranceEndorsementServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea reinsurance endorsement approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaReinsuranceEndorsementOpen(ByVal statusCode As String) As List(Of EmeaReinsuranceEndorsementServiceRow)
            Dim result As New List(Of EmeaReinsuranceEndorsementServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ENDORSEMENT_NO, REINSURANCE_REF, COUNTRY_CODE, CARGO_CLASS, CANCELLED_FLAG FROM dbo.EMEA_REINSURANCE_ENDORSEMENT WHERE STATUS_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", statusCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaReinsuranceEndorsementServiceRow()
                            rec.EndorsementNo = rdr.GetString(0)
                            rec.ReinsuranceRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.CargoClass = rdr.GetString(3)
                            rec.CancelledFlag = rdr.GetBoolean(4)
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
