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

    ''' <summary>Emea marine currency record as stored by the back office.</summary>
    Public Class EmeaMarineCurrencyServiceRow
        Public Property CurrencyNo As String
        Public Property MarineRef As String
        Public Property CountryCode As String
        Public Property PortOfDischarge As String
        Public Property UpdatedTs As DateTime
        Public Property CreatedTs As DateTime
        Public Property RatePct As Decimal
        Public Property SurveyorRef As String
        Public Property VoyageRef As String
        Public Property Remarks As String
        Public Property ContainerCount As Integer
        Public Property CancelledFlag As Boolean
        Public Property Quantity As Integer
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Emea marine currency validates for the monthly bordereau.
    ''' </summary>
    Public Class EmeaMarineCurrencyService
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
        ''' Emea marine currency screens after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCurrencyNo(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CurrencyNo) Then
                problems.Add("Currency no is required")
            ElseIf rec.CurrencyNo.Length > 12 Then
                problems.Add("Currency no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateMarineRef(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.MarineRef) Then
                problems.Add("Marine ref is required")
            ElseIf rec.MarineRef.Length > 16 Then
                problems.Add("Marine ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency enriches for sanction screening.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency reconciles for the claims handler queue.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency allocates for the nightly close.
        ''' </summary>
        Private Function ValidateUpdatedTs(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.UpdatedTs < New DateTime(2005, 1, 1) Then
                problems.Add("Updated ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency extracts for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2007, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency enriches for sanction screening.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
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
        ''' Emea marine currency validates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency archives after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRemarks(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.Remarks) Then
                problems.Add("Remarks is required")
            ElseIf rec.Remarks.Length > 120 Then
                problems.Add("Remarks is longer than 120 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency validates for the nightly close.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ContainerCount < 0 Then
                problems.Add("Container count cannot be negative")
            End If
            If rec.ContainerCount > 5000000 Then
                problems.Add("Container count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCancelledFlag(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency flags for the claims handler queue.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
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
        ''' Emea marine currency approves for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As EmeaMarineCurrencyServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2001, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea marine currency approves for sanction screening.
        ''' </summary>
        Public Function FindEmeaMarineCurrencyOpen(ByVal containerCount As Integer) As List(Of EmeaMarineCurrencyServiceRow)
            Dim result As New List(Of EmeaMarineCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, UPDATED_TS FROM dbo.EMEA_MARINE_CURRENCY WHERE CONTAINER_COUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", containerCount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
                            rec.UpdatedTs = rdr.GetDateTime(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea marine currency extracts once the treaty year rolls over.
        ''' </summary>
        Public Function FindEmeaMarineCurrencyOpen2(ByVal createdTs As DateTime) As List(Of EmeaMarineCurrencyServiceRow)
            Dim result As New List(Of EmeaMarineCurrencyServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT CURRENCY_NO, MARINE_REF, COUNTRY_CODE, PORT_OF_DISCHARGE, UPDATED_TS FROM dbo.EMEA_MARINE_CURRENCY WHERE CREATED_TS = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdTs)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaMarineCurrencyServiceRow()
                            rec.CurrencyNo = rdr.GetString(0)
                            rec.MarineRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.PortOfDischarge = rdr.GetString(3)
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
