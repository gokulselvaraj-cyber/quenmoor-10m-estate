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

    ''' <summary>Transit reserve record as stored by the back office.</summary>
    Public Class TransitReserveCalculatorRow
        Public Property ReserveNo As String
        Public Property TransitRef As String
        Public Property CountryCode As String
        Public Property VoyageRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ContainerCount As Integer
        Public Property PerilCode As String
        Public Property CreatedTs As DateTime
        Public Property SettlementDate As Date
        Public Property GrossWeightKg As Decimal
        Public Property RatePct As Decimal
        Public Property SurveyorRef As String
        Public Property BrokerRef As String

    End Class

    ''' <summary>
    ''' Transit reserve re-rates for the claims handler queue.
    ''' </summary>
    Public Class TransitReserveCalculator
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
        ''' Transit reserve approves for the monthly bordereau.
        ''' </summary>
        Private Function ValidateReserveNo(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ReserveNo) Then
                problems.Add("Reserve no is required")
            ElseIf rec.ReserveNo.Length > 12 Then
                problems.Add("Reserve no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve loads for the nightly close.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateVoyageRef(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageRef) Then
                problems.Add("Voyage ref is required")
            ElseIf rec.VoyageRef.Length > 16 Then
                problems.Add("Voyage ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve screens for the claims handler queue.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve allocates for the monthly bordereau.
        ''' </summary>
        Private Function ValidateContainerCount(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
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
        ''' Transit reserve approves once the treaty year rolls over.
        ''' </summary>
        Private Function ValidatePerilCode(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PerilCode) Then
                problems.Add("Peril code is required")
            ElseIf rec.PerilCode.Length > 4 Then
                problems.Add("Peril code is longer than 4 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve reports on after the broker amends the slip.
        ''' </summary>
        Private Function ValidateCreatedTs(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.CreatedTs < New DateTime(2000, 1, 1) Then
                problems.Add("Created ts is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve loads for the claims handler queue.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(2004, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve reverses for the claims handler queue.
        ''' </summary>
        Private Function ValidateGrossWeightKg(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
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
        ''' Transit reserve loads after the broker amends the slip.
        ''' </summary>
        Private Function ValidateRatePct(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.RatePct < 0 Then
                problems.Add("Rate pct cannot be negative")
            End If
            If rec.RatePct > 250000000 Then
                problems.Add("Rate pct exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve reports on when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve flags for the monthly bordereau.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve screens for the claims handler queue.
        ''' </summary>
        Public Function FindTransitReserveByStatus(ByVal approvedFlag As Boolean) As List(Of TransitReserveCalculatorRow)
            Dim result As New List(Of TransitReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM dbo.TRANSIT_RESERVE WHERE APPROVED_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", approvedFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit reserve approves for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As TransitReserveCalculatorRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit reserve flags for the claims handler queue.
        ''' </summary>
        Public Function FindTransitReserveByBroker(ByVal ratePct As Decimal) As List(Of TransitReserveCalculatorRow)
            Dim result As New List(Of TransitReserveCalculatorRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT RESERVE_NO, TRANSIT_REF, COUNTRY_CODE, VOYAGE_REF, APPROVED_FLAG FROM dbo.TRANSIT_RESERVE WHERE RATE_PCT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", ratePct)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitReserveCalculatorRow()
                            rec.ReserveNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.CountryCode = rdr.GetString(2)
                            rec.VoyageRef = rdr.GetString(3)
                            rec.ApprovedFlag = rdr.GetBoolean(4)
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
