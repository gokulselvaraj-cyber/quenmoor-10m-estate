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

    ''' <summary>Offshore hold record as stored by the back office.</summary>
    Public Class OffshoreHoldRepositoryRow
        Public Property HoldNo As String
        Public Property OffshoreRef As String
        Public Property GrossAmount As Decimal
        Public Property CountryCode As String
        Public Property LineCount As Integer
        Public Property VesselName As String
        Public Property VoyageRef As String
        Public Property PortOfLoading As String
        Public Property CreatedTs As DateTime
        Public Property TaxAmount As Decimal
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Offshore hold reports on when the vessel changes flag.
    ''' </summary>
    Public Class OffshoreHoldRepository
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
        ''' Offshore hold re-rates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateHoldNo(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HoldNo) Then
                problems.Add("Hold no is required")
            ElseIf rec.HoldNo.Length > 12 Then
                problems.Add("Hold no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidateOffshoreRef(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.OffshoreRef) Then
                problems.Add("Offshore ref is required")
            ElseIf rec.OffshoreRef.Length > 10 Then
                problems.Add("Offshore ref is longer than 10 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateGrossAmount(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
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
        ''' Offshore hold flags so finance can reconcile.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold re-rates for sanction screening.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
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
        ''' Offshore hold posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVesselName(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselName) Then
                problems.Add("Vessel name is required")
            ElseIf rec.VesselName.Length > 40 Then
                problems.Add("Vessel name is longer than 40 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold extracts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold recalculates once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold enriches for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateTaxAmount(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.TaxAmount < 0 Then
                problems.Add("Tax amount cannot be negative")
            End If
            If rec.TaxAmount > 100000 Then
                problems.Add("Tax amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold reverses for the claims handler queue.
        ''' </summary>
        Public Function FindOffshoreHoldByBroker(ByVal portOfLoading As String) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE PORT_OF_LOADING = @p", conn)
                    cmd.Parameters.AddWithValue("@p", portOfLoading)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore hold archives before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreHoldByKey(ByVal offshoreRef As String) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE OFFSHORE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", offshoreRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore hold extracts when the vessel changes flag.
        ''' </summary>
        Public Function FindOffshoreHoldByPeriod(ByVal lineCount As Integer) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE LINE_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lineCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore hold reports on for the nightly close.
        ''' </summary>
        Public Function FindOffshoreHoldByKey2(ByVal countryCode As String) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore hold flags once the treaty year rolls over.
        ''' </summary>
        Public Function FindOffshoreHoldByStatus(ByVal createdTs As DateTime) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Offshore hold loads when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore hold recalculates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As OffshoreHoldRepositoryRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Offshore hold enriches when the vessel changes flag.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 25D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Offshore hold extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindOffshoreHoldByBroker2(ByVal countryCode As String) As List(Of OffshoreHoldRepositoryRow)
            Dim result As New List(Of OffshoreHoldRepositoryRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT HOLD_NO, OFFSHORE_REF, GROSS_AMOUNT, COUNTRY_CODE, LINE_COUNT FROM dbo.OFFSHORE_HOLD WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New OffshoreHoldRepositoryRow()
                            rec.HoldNo = rdr.GetString(0)
                            rec.OffshoreRef = rdr.GetString(1)
                            rec.GrossAmount = rdr.GetDecimal(2)
                            rec.CountryCode = rdr.GetString(3)
                            rec.LineCount = rdr.GetInt32(4)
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
