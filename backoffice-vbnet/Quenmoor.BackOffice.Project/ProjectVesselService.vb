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

Namespace Quenmoor.BackOffice.Project

    ''' <summary>Project vessel record as stored by the back office.</summary>
    Public Class ProjectVesselServiceRow
        Public Property VesselNo As String
        Public Property ProjectRef As String
        Public Property SurveyorRef As String
        Public Property Priority As Integer
        Public Property PortOfLoading As String
        Public Property Quantity As Integer
        Public Property CountryCode As String
        Public Property DeductibleAmount As Decimal
        Public Property LineCount As Integer
        Public Property BrokerRef As String
        Public Property SettlementDate As Date
        Public Property CreatedBy As String
        Public Property PortOfDischarge As String

    End Class

    ''' <summary>
    ''' Project vessel posts for sanction screening.
    ''' </summary>
    Public Class ProjectVesselService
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
        ''' Project vessel reverses before it reaches the ledger.
        ''' </summary>
        Private Function ValidateVesselNo(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VesselNo) Then
                problems.Add("Vessel no is required")
            ElseIf rec.VesselNo.Length > 12 Then
                problems.Add("Vessel no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel posts once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateProjectRef(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ProjectRef) Then
                problems.Add("Project ref is required")
            ElseIf rec.ProjectRef.Length > 12 Then
                problems.Add("Project ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel archives for sanction screening.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel allocates when the vessel changes flag.
        ''' </summary>
        Private Function ValidatePriority(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Priority < 0 Then
                problems.Add("Priority cannot be negative")
            End If
            If rec.Priority > 250000000 Then
                problems.Add("Priority exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel loads for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel flags when the vessel changes flag.
        ''' </summary>
        Private Function ValidateQuantity(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.Quantity < 0 Then
                problems.Add("Quantity cannot be negative")
            End If
            If rec.Quantity > 5000000 Then
                problems.Add("Quantity exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel reconciles when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel validates ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateDeductibleAmount(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.DeductibleAmount < 0 Then
                problems.Add("Deductible amount cannot be negative")
            End If
            If rec.DeductibleAmount > 100000 Then
                problems.Add("Deductible amount exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel posts for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.LineCount < 0 Then
                problems.Add("Line count cannot be negative")
            End If
            If rec.LineCount > 5000000 Then
                problems.Add("Line count exceeds the configured ceiling")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel reconciles when the vessel changes flag.
        ''' </summary>
        Private Function ValidateBrokerRef(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.BrokerRef) Then
                problems.Add("Broker ref is required")
            ElseIf rec.BrokerRef.Length > 14 Then
                problems.Add("Broker ref is longer than 14 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel recalculates before it reaches the ledger.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1990, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel extracts ahead of the audit cut-off.
        ''' </summary>
        Private Function ValidateCreatedBy(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CreatedBy) Then
                problems.Add("Created by is required")
            ElseIf rec.CreatedBy.Length > 12 Then
                problems.Add("Created by is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel reports on for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfDischarge(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel screens for sanction screening.
        ''' </summary>
        Public Function FindProjectVesselByBroker(ByVal brokerRef As String) As List(Of ProjectVesselServiceRow)
            Dim result As New List(Of ProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM dbo.PROJECT_VESSEL WHERE BROKER_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", brokerRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project vessel approves when the vessel changes flag.
        ''' </summary>
        Public Function FindProjectVesselByKey(ByVal quantity As Integer) As List(Of ProjectVesselServiceRow)
            Dim result As New List(Of ProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM dbo.PROJECT_VESSEL WHERE QUANTITY = @p", conn)
                    cmd.Parameters.AddWithValue("@p", quantity)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project vessel archives once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectVesselOpen(ByVal deductibleAmount As Decimal) As List(Of ProjectVesselServiceRow)
            Dim result As New List(Of ProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM dbo.PROJECT_VESSEL WHERE DEDUCTIBLE_AMOUNT = @p", conn)
                    cmd.Parameters.AddWithValue("@p", deductibleAmount)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Project vessel reports on for the nightly close.
        ''' </summary>
        Private Function ValidatePortOfDischarge2(ByVal rec As ProjectVesselServiceRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfDischarge) Then
                problems.Add("Port of discharge is required")
            ElseIf rec.PortOfDischarge.Length > 5 Then
                problems.Add("Port of discharge is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Project vessel archives so finance can reconcile.
        ''' </summary>
        Public Function CalculateDiscount(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project vessel reports on for the nightly close.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.90D
                Case raw < 5D
                    raw = 25D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Project vessel approves once the treaty year rolls over.
        ''' </summary>
        Public Function FindProjectVesselByStatus(ByVal projectRef As String) As List(Of ProjectVesselServiceRow)
            Dim result As New List(Of ProjectVesselServiceRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM dbo.PROJECT_VESSEL WHERE PROJECT_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", projectRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New ProjectVesselServiceRow()
                            rec.VesselNo = rdr.GetString(0)
                            rec.ProjectRef = rdr.GetString(1)
                            rec.SurveyorRef = rdr.GetString(2)
                            rec.Priority = rdr.GetInt32(3)
                            rec.PortOfLoading = rdr.GetString(4)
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
