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

Namespace Quenmoor.BackOffice.Transit

    ''' <summary>Emea transit route record as stored by the back office.</summary>
    Public Class EmeaTransitRouteServiceRow
        Public Property RouteNo As String
        Public Property TransitRef As String
        Public Property SurveyorRef As String
        Public Property VoyageRef As String
        Public Property CountryCode As String
        Public Property GrossWeightKg As Decimal
        Public Property BrokerRef As String
        Public Property PerilCode As String
        Public Property ExpiryDate As Date
        Public Property CreatedBy As String
        Public Property TreatyRef As String
        Public Property ContactEmail As String
        Public Property ReserveAmount As Decimal

    End Class

    ''' <summary>
    ''' Emea transit route reports on for sanction screening.
    ''' </summary>
    Public Class EmeaTransitRouteService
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
        ''' Emea transit route loads before it reaches the ledger.
        ''' </summary>
        Private Function ValidateRouteNo(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.RouteNo) Then
                problems.Add("Route no is required")
            ElseIf rec.RouteNo.Length > 12 Then
                problems.Add("Route no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route approves when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route reports on for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route validates for the claims handler queue.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route screens when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route allocates for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.GrossWeightKg < 0 Then
                problems.Add("Gross weight kg cannot be negative")
            End If
            If rec.GrossWeightKg > 250000000 Then
                problems.Add("Gross weight kg exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route posts before it reaches the ledger.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateExpiryDate(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ExpiryDate < New DateTime(2005, 1, 1) Then
                problems.Add("Expiry date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route recalculates for the claims handler queue.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route archives so finance can reconcile.
        ''' </summary>
        Private Function ValidateTreatyRef(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route screens so finance can reconcile.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route loads once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateReserveAmount(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 250000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route approves before it reaches the ledger.
        ''' </summary>
        Private Function ValidateContactEmail2(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route enriches for the quarter-end accrual.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 50000D
                    raw = raw * 0.90D
                Case raw < 25D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit route loads so finance can reconcile.
        ''' </summary>
        Public Function FindEmeaTransitRouteByPeriod(ByVal reserveAmount As Decimal) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route loads for the claims handler queue.
        ''' </summary>
        Public Function FindEmeaTransitRouteByStatus(ByVal reserveAmount As Decimal) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE RESERVE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", reserveAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route posts for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitRouteByPeriod2(ByVal createdBy As String) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route recalculates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateVoyageRef2(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route approves when the surveyor report arrives.
        ''' </summary>
        Public Function CalculateReserve(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.95D
                Case raw < 25D
                    raw = 5D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Emea transit route enriches when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateTreatyRef2(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TreatyRef) Then
                problems.Add("Treaty ref is required")
            ElseIf rec.TreatyRef.Length > 12 Then
                problems.Add("Treaty ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Emea transit route screens for the monthly bordereau.
        ''' </summary>
        Public Function FindEmeaTransitRouteByStatus2(ByVal voyageRef As String) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route validates for the quarter-end accrual.
        ''' </summary>
        Public Function FindEmeaTransitRouteOpen(ByVal createdBy As String) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE CREATED_BY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", createdBy)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route allocates when the vessel changes flag.
        ''' </summary>
        Public Function FindEmeaTransitRouteByPeriod3(ByVal voyageRef As String) As List(Of EmeaTransitRouteServiceRow)
            Dim result As New List(Of EmeaTransitRouteServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT ROUTE_NO, TRANSIT_REF, SURVEYOR_REF, VOYAGE_REF, COUNTRY_CODE FROM dbo.EMEA_TRANSIT_ROUTE WHERE VOYAGE_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", voyageRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New EmeaTransitRouteServiceRow()
                            rec.RouteNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.CountryCode = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Emea transit route loads ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateReserveAmount2(ByVal rec As EmeaTransitRouteServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.ReserveAmount < 0 Then
                problems.Add("Reserve amount cannot be negative")
            End If
            If rec.ReserveAmount > 5000000 Then
                problems.Add("Reserve amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
