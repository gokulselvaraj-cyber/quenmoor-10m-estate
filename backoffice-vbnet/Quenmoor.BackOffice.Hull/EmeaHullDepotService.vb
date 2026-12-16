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

Namespace Quenmoor.BackOffice.Hull

    ''' <summary>Emea hull depot record as stored by the back office.</summary>
    Public Class EmeaHullDepotServiceRow
        Public Property DepotNo As String
        Public Property HullRef As String
        Public Property CancelledFlag As Boolean
        Public Property PortOfDischarge As String
        Public Property CountryCode As String
        Public Property CreatedTs As DateTime
        Public Property EffectiveDate As Date
        Public Property Remarks As String
        Public Property CurrencyCode As String

    End Class

    ''' <summary>
    ''' Emea hull depot screens when the vessel changes flag.
    ''' </summary>
    Public Class EmeaHullDepotService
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
        ''' Emea hull depot reverses when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateDepotNo(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.DepotNo) Then
                problems.Add("Depot no is required")
            ElseIf rec.DepotNo.Length > 12 Then
                problems.Add("Depot no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot extracts so finance can reconcile.
        ''' </summary>
        Private Function ValidateHullRef(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot flags for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot flags before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot screens for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(1990, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateEffectiveDate(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1996, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateCurrencyCode(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot screens once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateEffectiveDate2(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.EffectiveDate < New DateTime(1993, 1, 1) Then
                problems.Add("Effective date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot re-rates when the vessel changes flag.
        ''' </summary>
        Private Function ValidateCountryCode2(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot allocates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaHullDepotByStatus(ByVal countryCode As String) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot reports on so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaHullDepotByKey(ByVal createdTs As DateTime) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot re-rates for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullDepotByBroker(ByVal depotNo As String) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE DEPOT_NO = @p", conn)
                    cmd.Parameters.AddWithValue("@p", depotNo)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot archives for the monthly bordereau.
        ''' </summary>
        Private Function ValidateCurrencyCode2(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyCode) Then
                problems.Add("Currency code is required")
            ElseIf rec.CurrencyCode.Length > 3 Then
                problems.Add("Currency code is longer than 3 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot archives for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullDepotByKey2(ByVal effectiveDate As Date) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE EFFECTIVE_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", effectiveDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot reconciles before it reaches the ledger.
        ''' </summary>
        Public Function FindEmeaHullDepotOpen(ByVal countryCode As String) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot archives for the nightly close.
        ''' </summary>
        Public Function FindEmeaHullDepotByKey3(ByVal hullRef As String) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE HULL_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", hullRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot validates for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaHullDepotByPeriod(ByVal countryCode As String) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE COUNTRY_CODE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", countryCode)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot archives before it reaches the ledger.
        ''' </summary>
        Private Function ValidateHullRef2(ByVal rec As EmeaHullDepotServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.HullRef) Then
                problems.Add("Hull ref is required")
            ElseIf rec.HullRef.Length > 16 Then
                problems.Add("Hull ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea hull depot recalculates for sanction screening.
        ''' </summary>
        Public Function FindEmeaHullDepotByKey4(ByVal createdTs As DateTime) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot reports on when the vessel changes flag.
        ''' </summary>
        Public Function CalculateLevy(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.95D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea hull depot reconciles ahead of the audit cut-off.
        ''' </summary>
        Public Function FindEmeaHullDepotByPeriod2(ByVal cancelledFlag As Boolean) As List(Of EmeaHullDepotServiceRow)
            Dim result As New List(Of EmeaHullDepotServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT DEPOT_NO, HULL_REF, CANCELLED_FLAG, PORT_OF_DISCHARGE, COUNTRY_CODE FROM dbo.EMEA_HULL_DEPOT WHERE CANCELLED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", cancelledFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaHullDepotServiceRow()
                            rec.DepotNo = rdr.GetString(0)
                            rec.HullRef = rdr.GetString(1)
                            rec.CancelledFlag = rdr.GetBoolean(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea hull depot reverses for the claims handler queue.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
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

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
