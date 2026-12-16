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

Namespace Quenmoor.BackOffice.Offshore

    ''' <summary>Offshore currency record as stored by the back office.</summary>
    Public Class OffshoreCurrencyImporterRow
        Public Property CurrencyNo As String
        Public Property OffshoreRef As String
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property BrokerRef As String
        Public Property VoyageRef As String
        Public Property TreatyRef As String
        Public Property PortOfLoading As String
        Public Property GrossAmount As Decimal
        Public Property ApprovedFlag As Boolean
        Public Property Quantity As Integer
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore currency loads for the monthly bordereau.
    ''' </summary>
    Public Class OffshoreCurrencyImporter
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
        ''' Offshore currency approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 16 Then
                problems.Add("Offshore ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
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
        ''' Offshore currency approves when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency flags when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency posts for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency posts for sanction screening.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossAmount < 0 Then
                problems.Add("Gross amount cannot be negative")
            End If
            If rec.GrossAmount > 5000000 Then
                problems.Add("Gross amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency posts when the vessel changes flag.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency posts for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 100000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency posts after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2002, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency flags once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency enriches after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency enriches when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate2(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency validates for sanction screening.
        ''' </summary>
        Private Function ValidateQuantity2(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 250000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreCurrencyByKey(ByVal offshoreRef As String) As List(Of OffshoreCurrencyImporterRow)
            Dim result As New List(Of OffshoreCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM dbo.OFFSHORE_CURRENCY WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore currency screens ahead of the audit cut-off.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore currency reverses after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 250000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency re-rates once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreCurrencyByStatus(ByVal lineCount As Integer) As List(Of OffshoreCurrencyImporterRow)
            Dim result As New List(Of OffshoreCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM dbo.OFFSHORE_CURRENCY WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore currency screens for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency validates before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreCurrencyByStatus2(ByVal approvedFlag As Boolean) As List(Of OffshoreCurrencyImporterRow)
            Dim result As New List(Of OffshoreCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM dbo.OFFSHORE_CURRENCY WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
                            rec.BrokerRef = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore currency reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateApprovedFlag2(ByVal rec As OffshoreCurrencyImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Offshore currency approves before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreCurrencyOpen(ByVal settlementDate As Date) As List(Of OffshoreCurrencyImporterRow)
            Dim result As New List(Of OffshoreCurrencyImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM dbo.OFFSHORE_CURRENCY WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreCurrencyImporterRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.LineCount = rdr.GetInt32(3)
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
