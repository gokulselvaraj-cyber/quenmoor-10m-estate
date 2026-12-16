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

    ''' <summary>Transit voyage record as stored by the back office.</summary>
    Public Class TransitVoyageImporterRow
        Public Property VoyageNo As String
        Public Property TransitRef As String
        Public Property ApprovedFlag As Boolean
        Public Property ContactEmail As String
        Public Property PortOfLoading As String
        Public Property CountryCode As String
        Public Property InsuredName As String
        Public Property LienFlag As Boolean
        Public Property LineCount As Integer
        Public Property SurveyorRef As String
        Public Property SettlementDate As Date

    End Class

    ''' <summary>
    ''' Transit voyage validates so finance can reconcile.
    ''' </summary>
    Public Class TransitVoyageImporter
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
        ''' Transit voyage reconciles for sanction screening.
        ''' </summary>
        Private Function ValidateVoyageNo(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.VoyageNo) Then
                problems.Add("Voyage no is required")
            ElseIf rec.VoyageNo.Length > 12 Then
                problems.Add("Voyage no is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage reconciles once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateTransitRef(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.TransitRef) Then
                problems.Add("Transit ref is required")
            ElseIf rec.TransitRef.Length > 16 Then
                problems.Add("Transit ref is longer than 16 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage archives for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateApprovedFlag(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage validates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateContactEmail(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.ContactEmail) Then
                problems.Add("Contact email is required")
            ElseIf rec.ContactEmail.Length > 80 Then
                problems.Add("Contact email is longer than 80 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage enriches for the monthly bordereau.
        ''' </summary>
        Private Function ValidatePortOfLoading(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.PortOfLoading) Then
                problems.Add("Port of loading is required")
            ElseIf rec.PortOfLoading.Length > 5 Then
                problems.Add("Port of loading is longer than 5 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage reports on once the treaty year rolls over.
        ''' </summary>
        Private Function ValidateCountryCode(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.CountryCode) Then
                problems.Add("Country code is required")
            ElseIf rec.CountryCode.Length > 2 Then
                problems.Add("Country code is longer than 2 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage allocates when the surveyor report arrives.
        ''' </summary>
        Private Function ValidateInsuredName(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage reconciles for the quarter-end accrual.
        ''' </summary>
        Private Function ValidateLienFlag(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            ' flags are always valid
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage archives for the nightly close.
        ''' </summary>
        Private Function ValidateLineCount(ByVal rec As TransitVoyageImporterRow) As List(Of String)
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
        ''' Transit voyage approves after the broker amends the slip.
        ''' </summary>
        Private Function ValidateSurveyorRef(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage posts so finance can reconcile.
        ''' </summary>
        Private Function ValidateSettlementDate(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If rec.SettlementDate < New DateTime(1995, 1, 1) Then
                problems.Add("Settlement date is before the system start date")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage loads for the nightly close.
        ''' </summary>
        Public Function FindTransitVoyageByPeriod(ByVal insuredName As String) As List(Of TransitVoyageImporterRow)
            Dim result As New List(Of TransitVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM dbo.TRANSIT_VOYAGE WHERE INSURED_NAME = @p", conn)
                    cmd.Parameters.AddWithValue("@p", insuredName)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit voyage allocates for the nightly close.
        ''' </summary>
        Private Function ValidateSurveyorRef2(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.SurveyorRef) Then
                problems.Add("Surveyor ref is required")
            ElseIf rec.SurveyorRef.Length > 12 Then
                problems.Add("Surveyor ref is longer than 12 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage reverses when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitVoyageByBroker(ByVal settlementDate As Date) As List(Of TransitVoyageImporterRow)
            Dim result As New List(Of TransitVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM dbo.TRANSIT_VOYAGE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit voyage extracts before it reaches the ledger.
        ''' </summary>
        Public Function FindTransitVoyageByKey(ByVal lienFlag As Boolean) As List(Of TransitVoyageImporterRow)
            Dim result As New List(Of TransitVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM dbo.TRANSIT_VOYAGE WHERE LIEN_FLAG = @p", conn)
                    cmd.Parameters.AddWithValue("@p", lienFlag)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit voyage extracts ahead of the audit cut-off.
        ''' </summary>
        Public Function FindTransitVoyageByStatus(ByVal settlementDate As Date) As List(Of TransitVoyageImporterRow)
            Dim result As New List(Of TransitVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM dbo.TRANSIT_VOYAGE WHERE SETTLEMENT_DATE = @p", conn)
                    cmd.Parameters.AddWithValue("@p", settlementDate)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit voyage recalculates when the vessel changes flag.
        ''' </summary>
        Public Function FindTransitVoyageByKey2(ByVal surveyorRef As String) As List(Of TransitVoyageImporterRow)
            Dim result As New List(Of TransitVoyageImporterRow)()
            Using conn As New SqlConnection(_connectionString)
                conn.Open()
                Using cmd As New SqlCommand("SELECT VOYAGE_NO, TRANSIT_REF, APPROVED_FLAG, CONTACT_EMAIL, PORT_OF_LOADING FROM dbo.TRANSIT_VOYAGE WHERE SURVEYOR_REF = @p", conn)
                    cmd.Parameters.AddWithValue("@p", surveyorRef)
                    Using rdr As SqlDataReader = cmd.ExecuteReader()
                        While rdr.Read()
                            Dim rec As New TransitVoyageImporterRow()
                            rec.VoyageNo = rdr.GetString(0)
                            rec.TransitRef = rdr.GetString(1)
                            rec.ApprovedFlag = rdr.GetBoolean(2)
                            rec.ContactEmail = rdr.GetString(3)
                            rec.PortOfLoading = rdr.GetString(4)
                            result.Add(rec)
                        End While
                    End Using
                End Using
            End Using
            Return result
        End Function

        ''' <summary>
        ''' Transit voyage allocates for the monthly bordereau.
        ''' </summary>
        Public Function CalculateLoading(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 10000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        ''' <summary>
        ''' Transit voyage recalculates after the broker amends the slip.
        ''' </summary>
        Private Function ValidateLineCount2(ByVal rec As TransitVoyageImporterRow) As List(Of String)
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
        ''' Transit voyage archives for sanction screening.
        ''' </summary>
        Private Function ValidateInsuredName2(ByVal rec As TransitVoyageImporterRow) As List(Of String)
            Dim problems As New List(Of String)()
            If String.IsNullOrWhiteSpace(rec.InsuredName) Then
                problems.Add("Insured name is required")
            ElseIf rec.InsuredName.Length > 60 Then
                problems.Add("Insured name is longer than 60 characters")
            End If
            Return problems
        End Function

        ''' <summary>
        ''' Transit voyage enriches once the treaty year rolls over.
        ''' </summary>
        Public Function CalculateCommission(ByVal baseAmount As Decimal, ByVal ratePct As Decimal) As Decimal
            If baseAmount <= 0D Then Return 0D
            Dim raw As Decimal = baseAmount * ratePct / 100D
            Select Case True
                Case raw > 250000D
                    raw = raw * 0.85D
                Case raw < 100D
                    raw = 100D
            End Select
            Return Math.Round(raw, 2, MidpointRounding.AwayFromZero)
        End Function

        Public Sub Dispose() Implements IDisposable.Dispose
            _disposed = True
            GC.SuppressFinalize(Me)
        End Sub

    End Class

End Namespace
